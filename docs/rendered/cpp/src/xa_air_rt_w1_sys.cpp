// [Alien pure view (cpp) | 27 fns, 0 structs | 0 effectful]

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

/// Classifies an ASCII byte as S-expression whitespace (2), delimiter (1), or atom byte (0).
[[nodiscard]] AlVal xa_air_rt_w1s_delim_code(auto b) {
  if ((b == int64_t{32}) || (b == int64_t{9}) || (b == int64_t{10}) || (b == int64_t{13})) {
    return int64_t{2};
  } else if ((b == int64_t{40}) ||
    (b == int64_t{41}) ||
    (b == int64_t{59}) ||
    (b == int64_t{34}) ||
    (b == int64_t{39}) ||
    (b == int64_t{44}) ||
    (b == int64_t{96})) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Builds the 256-byte parse-lisp delimiter classification LUT (rt_d_w1s_pl_delim) from 255 down to 0.
[[nodiscard]] AlVal xa_air_rt_w1s_delim_bytes_rev(auto b, auto acc) {
  if (b < int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_w1s_delim_bytes_rev(
      (b - int64_t{1}),
      al_cons(xa_air_rt_w1s_delim_code(b), acc)
    );
  }
}

/// Public export returning Wave 1 System static (data ...) forms: reader delimiter table,
/// parser/formatter keyword strings, and arena/apply/OS/exec error messages.
[[nodiscard]] AlVal xa_air_rt_w1s_data() {
  return al_cons(al_list(
    al_sym("data"),
    "rt_d_w1s_pl_delim",
    "raw",
    xa_air_rt_w1s_delim_bytes_rev(int64_t{255}, nullptr)
  ), sexp(
    sexp(
      al_sym("data"),
      "rt_d_w1s_arena_depth",
      "string",
      "with-arena nesting depth exceeded"
    ),
    sexp(al_sym("data"), "rt_d_w1s_ap_pre", "string", "Arity mismatch: apply of "),
    sexp(
      al_sym("data"),
      "rt_d_w1s_ap_post",
      "string",
      " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n"
    ),
    sexp(al_sym("data"), "rt_d_w1s_io", "string", "File I/O error\n"),
    sexp(al_sym("data"), "rt_d_w1s_sb_mmap", "string", "mmap-file not allowed in sandbox"),
    sexp(al_sym("data"), "rt_d_w1s_mmf_notreg", "string", "mmap-file: not a regular file\n"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_rf_toolarge",
      "string",
      "read-file: input exceeds 67108864-byte limit"
    ),
    sexp(al_sym("data"), "rt_d_w1s_sb_mem", "string", "Sandbox memory limit exceeded"),
    sexp(al_sym("data"), "rt_d_w1s_sexec_pre", "string", "sys-exec: cannot execute '"),
    sexp(al_sym("data"), "rt_d_w1s_pspawn_pre", "string", "proc-spawn: cannot execute '"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_rl_toolarge",
      "string",
      "read-line exceeded 16 MiB limit\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_proc_handle",
      "string",
      "proc: invalid or closed handle\n"
    ),
    sexp(al_sym("data"), "rt_d_w1s_proc_full", "string", "proc-spawn: process table full\n"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_argv_big",
      "string",
      "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_argv_bytes",
      "string",
      "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_sexec_post",
      "string",
      "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
    ),
    sexp(al_sym("data"), "rt_d_w1s_sexec_post2", "string", "'"),
    sexp(al_sym("data"), "rt_d_w1s_usrbin", "string", "/usr/bin/"),
    sexp(al_sym("data"), "rt_d_w1s_bin", "string", "/bin/"),
    sexp(al_sym("data"), "rt_d_w1s_usrlocbin", "string", "/usr/local/bin/"),
    sexp(al_sym("data"), "rt_d_w1s_quote", "string", "quote"),
    sexp(al_sym("data"), "rt_d_w1s_qq", "string", "quasiquote"),
    sexp(al_sym("data"), "rt_d_w1s_unq", "string", "unquote"),
    sexp(al_sym("data"), "rt_d_w1s_unqs", "string", "unquote-splicing"),
    sexp(al_sym("data"), "rt_d_w1s_dot", "string", "."),
    sexp(al_sym("data"), "rt_d_w1s_veclit", "string", "__xa_vec_lit"),
    sexp(al_sym("data"), "rt_d_w1s_pl_ubar", "string", "Unterminated |symbol|"),
    sexp(al_sym("data"), "rt_d_w1s_pl_ustr", "string", "Unterminated string literal"),
    sexp(al_sym("data"), "rt_d_w1s_pl_unexp", "string", "Unexpected ')'"),
    sexp(al_sym("data"), "rt_d_w1s_pl_dang", "string", "Dangling quote before ')'"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_pl_uncl",
      "string",
      "Unclosed '(' or '#(' or dangling quote"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_pl_vdot",
      "string",
      "Dotted pair syntax not allowed inside vector literal"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_cli_args",
      "string",
      "invalid --args: expected exactly one proper list"
    ),
    sexp(al_sym("data"), "rt_d_w1s_fp_sp8", "string", "        "),
    sexp(al_sym("data"), "rt_d_w1s_fp_nl", "string", "\n"),
    sexp(al_sym("data"), "rt_d_w1s_fp_nl2", "string", "\n\n"),
    sexp(al_sym("data"), "rt_d_w1s_fp_defun_p", "string", "defun "),
    sexp(al_sym("data"), "rt_d_w1s_fp_let_p", "string", "let ("),
    sexp(al_sym("data"), "rt_d_w1s_fp_if_p", "string", "if "),
    sexp(al_sym("data"), "rt_d_w1s_fp_while_p", "string", "while "),
    sexp(al_sym("data"), "rt_d_w1s_fp_empty_p", "string", "()"),
    sexp(al_sym("data"), "rt_d_w1s_defun_k", "string", "defun"),
    sexp(al_sym("data"), "rt_d_w1s_let_k", "string", "let"),
    sexp(al_sym("data"), "rt_d_w1s_if_k", "string", "if"),
    sexp(al_sym("data"), "rt_d_w1s_list_k", "string", "list"),
    sexp(al_sym("data"), "rt_d_w1s_catch_k", "string", "catch-return"),
    sexp(al_sym("data"), "rt_d_w1s_while_k", "string", "while"),
    sexp(al_sym("data"), "rt_d_w1s_progn_k", "string", "progn"),
    sexp(al_sym("data"), "rt_d_w1s_and_k", "string", "and"),
    sexp(al_sym("data"), "rt_d_w1s_or_k", "string", "or"),
    sexp(al_sym("data"), "rt_d_w1s_turn_h1", "string", "===TURN "),
    sexp(al_sym("data"), "rt_d_w1s_turn_h2", "string", "===\n"),
    sexp(al_sym("data"), "rt_d_w1s_turn_e1", "string", "\n===END_TURN "),
    sexp(al_sym("data"), "rt_d_w1s_ok_pfx", "string", "OK "),
    sexp(al_sym("data"), "rt_d_w1s_bad_call", "string", "Unknown exported function"),
    sexp(al_sym("data"), "rt_d_w1s_dmn_pfx", "string", "xa-daemon-prefix"),
    sexp(al_sym("data"), "rt_d_w1s_dmn_comp", "string", "xa-daemon-compile"),
    sexp(al_sym("data"), "rt_d_w1s_vcf_err", "string", "error: "),
    sexp(al_sym("data"), "rt_d_w1s_vcf_unk", "string", "unknown option '"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_vcf_unk2",
      "string",
      "'\nusage: <program> [--call <fn>] [--args '(<arg> ...)'] [--gc-size <bytes>] [--bench <n>] [--gc-stats] [--profile] [-- <user args>]\n"
    ),
    sexp(al_sym("data"), "rt_d_w1s_vcf_miss", "string", "missing value for '"),
    sexp(al_sym("data"), "rt_d_w1s_vcf_miss2", "string", "'\n"),
    sexp(al_sym("data"), "rt_d_w1s_vcf_inv", "string", "invalid value '"),
    sexp(al_sym("data"), "rt_d_w1s_vcf_inv2", "string", "' for '"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_vcf_invgc",
      "string",
      "': expected a decimal integer from 0 to 4294967296 (sizes below 65536 use the 65536-byte minimum)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_vcf_invb",
      "string",
      "': expected a decimal integer from 0 to 4294967295\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_vcf_invs",
      "string",
      "': expected a decimal integer from 0 to 1099511627776 (sizes below 65536 use the 65536-byte minimum)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_vcf_invint",
      "string",
      "': expected an optional sign followed by decimal digits (e.g. -42)\n"
    ),
    sexp(al_sym("data"), "rt_d_w1s_fl_dd", "string", "--"),
    sexp(al_sym("data"), "rt_d_w1s_fl_gcsz", "string", "--gc-size"),
    sexp(al_sym("data"), "rt_d_w1s_fl_gcth", "string", "--gc-thresh"),
    sexp(al_sym("data"), "rt_d_w1s_fl_s", "string", "-s"),
    sexp(al_sym("data"), "rt_d_w1s_fl_bench", "string", "--bench"),
    sexp(al_sym("data"), "rt_d_w1s_fl_intarg", "string", "--int-arg"),
    sexp(al_sym("data"), "rt_d_w1s_fl_outelf", "string", "--out-elf"),
    sexp(al_sym("data"), "rt_d_w1s_fl_outhex", "string", "--out-elf-hex"),
    sexp(al_sym("data"), "rt_d_w1s_fl_call", "string", "--call"),
    sexp(
      al_sym("data"),
      "rt_d_w1s_val_flags",
      "string",
      "--call --arg --args --file-arg --file-arg2 --aln-file-arg --aln-manifest --out --out-elf --out-elf-hex --jit-aln --repl-init --repl-step --repl-reply --turn-sep --script-file"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w1s_bool_flags",
      "string",
      "--raw --format-program --gc-stats --profile --profile-json --sandbox-worker --compile-daemon --no-typecheck --strict-types"
    ),
    sexp(al_sym("data"), "rt_d_w1s_env_syncexit", "string", "ALIEN_SYNC_EXIT="),
    sexp(al_sym("data"), "rt_d_w1s_env_noprefault", "string", "ALIEN_NO_PREFAULT=")
  ));
}

/// Part 1 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 6 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_alloc_clo",
      sexp(
        sexp(al_sym("fn_ptr"), al_sym("i64")),
        sexp(al_sym("arity"), al_sym("i64")),
        sexp(al_sym("nenv"), al_sym("i64")),
        sexp(al_sym("self_val"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nenv"), int64_t{67108859}),
        sexp(
          al_sym("tailcall"),
          "rt_w1s_alloc_clo_slow",
          al_sym("fn_ptr"),
          al_sym("arity"),
          al_sym("nenv"),
          al_sym("self_val")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{40}, sexp(al_sym("shl"), al_sym("nenv"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("nxt"), al_sym("p")),
            sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1s_alloc_clo_slow",
            al_sym("fn_ptr"),
            al_sym("arity"),
            al_sym("nenv"),
            al_sym("self_val")
          )
        ),
        sexp(al_sym("hp-set"), al_sym("nxt")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{32})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("fn_ptr")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("arity")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("nenv")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{32}, al_sym("self_val")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("nenv")),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                al_sym("pp"),
                al_sym("i"),
                int64_t{8},
                int64_t{40},
                sexp(nullptr)
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{4}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_alloc_clo_slow",
      sexp(
        sexp(al_sym("fn_ptr"), al_sym("i64")),
        sexp(al_sym("arity"), al_sym("i64")),
        sexp(al_sym("nenv"), al_sym("i64")),
        sexp(al_sym("self_val"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("nenv"), int64_t{0}),
          sexp(al_sym(">"), al_sym("nenv"), int64_t{67108864})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{40}, sexp(al_sym("*"), al_sym("nenv"), int64_t{8}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{32})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("fn_ptr")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("arity")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("nenv")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{32}, al_sym("self_val")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nenv")),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("pp"),
              al_sym("i"),
              int64_t{8},
              int64_t{40},
              sexp(nullptr)
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{4}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_err_arity_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_arity"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_funcall",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("argc"), int64_t{1}),
        sexp(al_sym("tailcall"), "rt_w1s_err_arity_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("clo"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{0})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_call_clo",
          al_sym("clo"),
          sexp(al_sym("-"), al_sym("argc"), int64_t{1}),
          sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("argv")), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_apply",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("argc"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_w1s_err_arity_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(
            al_sym("clo"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("av")), int64_t{0})
          ),
          sexp(
            al_sym("tail"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              sexp(al_sym("-"), al_sym("argc"), int64_t{1}),
              int64_t{8},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1s_apply",
          al_sym("clo"),
          al_sym("tail"),
          sexp(al_sym("-"), al_sym("argc"), int64_t{2}),
          sexp(al_sym("+"), al_sym("av"), int64_t{8}),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_large_apply_kind",
      sexp(sexp(al_sym("clo"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_notfn"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("entry"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_add")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_mul")),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_list")),
            sexp(al_sym("ret"), int64_t{3})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_vec")),
            sexp(al_sym("ret"), int64_t{4})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_append")),
            sexp(al_sym("ret"), int64_t{5})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("entry"), sexp(al_sym("sym-addr"), "rt_b_string_append")),
            sexp(al_sym("ret"), int64_t{6})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("nm"), al_sym("val"), sexp(al_sym("call"), "rt_clo_name", al_sym("clo"))),
              sexp(
                al_sym("m1"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_str_append2",
                  sexp(al_sym("data"), "rt_d_w1s_ap_pre"),
                  al_sym("nm")
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(
                al_sym("call"),
                "rt_str_append2",
                al_sym("m1"),
                sexp(al_sym("data"), "rt_d_w1s_ap_post")
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_apply",
      sexp(
        sexp(al_sym("clo"), al_sym("val")),
        sexp(al_sym("tail"), al_sym("val")),
        sexp(al_sym("npfx"), al_sym("i64")),
        sexp(al_sym("prefix"), al_sym("i64")),
        sexp(al_sym("tick_p"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{4}),
            sexp(al_sym("u<="), al_sym("npfx"), int64_t{16})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arity"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("arity"), int64_t{0}),
                sexp(al_sym("<="), al_sym("arity"), int64_t{16}),
                sexp(al_sym("<="), al_sym("npfx"), al_sym("arity"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("buf_i"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69800})
                  ),
                  sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf_i"))),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tail")))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("npfx")),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    al_sym("buf"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("prefix")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("<"), al_sym("i"), al_sym("arity"))
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    al_sym("buf"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{15}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("cur"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("i"), al_sym("arity"))
                  ),
                  sexp(al_sym("tailcall"), "rt_call_clo", al_sym("clo"), al_sym("arity"), al_sym("buf_i"))
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_apply_slow",
        al_sym("clo"),
        al_sym("tail"),
        al_sym("npfx"),
        al_sym("prefix"),
        al_sym("tick_p")
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_apply_slow",
      sexp(
        sexp(al_sym("clo"), al_sym("val")),
        sexp(al_sym("tail"), al_sym("val")),
        sexp(al_sym("npfx"), al_sym("i64")),
        sexp(al_sym("prefix"), al_sym("i64")),
        sexp(al_sym("tick_p"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cnt"), al_sym("i64"), al_sym("npfx")),
          sexp(al_sym("cur"), al_sym("val"), al_sym("tail")),
          sexp(al_sym("kind"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("do_tick"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tick_p"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("cnt"), int64_t{1030}),
          sexp(
            al_sym("set!"),
            al_sym("kind"),
            sexp(al_sym("call"), "rt_w1s_large_apply_kind", al_sym("clo"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("not"), al_sym("do_tick")),
            sexp(al_sym("u<="), al_sym("cnt"), int64_t{1030})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cur")))),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c"), int64_t{7}), int64_t{1}),
                sexp(al_sym("<"), al_sym("cnt"), int64_t{1030})
              ),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("i64->val"), al_sym("c")))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("do_tick"), sexp(al_sym("call-void"), "rt_w1s_sb_tick")),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cnt"), int64_t{1031}),
            sexp(
              al_sym("set!"),
              al_sym("kind"),
              sexp(al_sym("call"), "rt_w1s_large_apply_kind", al_sym("clo"))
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
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_err_expects",
              sexp(al_sym("data"), "rt_d_ef_aplist"),
              sexp(al_sym("val->i64"), al_sym("cur"))
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("cnt"), int64_t{33554432}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{4}),
              sexp(al_sym("<="), al_sym("cnt"), int64_t{16})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("arity"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("arity"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("arity"), al_sym("cnt"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("buf_i"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69800})
                    ),
                    sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf_i"))),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("npfx")),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      al_sym("buf"),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("prefix")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("tail")),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      al_sym("buf"),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                        ),
                        int64_t{8}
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
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(al_sym("tailcall"), "rt_call_clo", al_sym("clo"), al_sym("cnt"), al_sym("buf_i"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("cnt"), int64_t{8}))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(
              al_sym("vec"),
              al_sym("val"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            ),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("cnt")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(
                al_sym("u<"),
                sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dst"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                ),
                sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tail")))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("npfx")),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  al_sym("dst"),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("prefix")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("dst"),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("npfx")),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(al_sym("*"), al_sym("i"), int64_t{8})
                  ),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("prefix")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("tail")),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                    sexp(al_sym("*"), al_sym("i"), int64_t{8})
                  ),
                  sexp(
                    al_sym("val->i64"),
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
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_variadic_add", al_sym("vec"), al_sym("cnt"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_variadic_mul", al_sym("vec"), al_sym("cnt"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
            sexp(al_sym("tailcall"), "rt_variadic_list", al_sym("vec"), al_sym("cnt"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{4}),
            sexp(al_sym("ret"), al_sym("vec"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_variadic_append", al_sym("vec"), al_sym("cnt"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{6}),
            sexp(
              al_sym("tailcall"),
              "rt_variadic_string_append",
              al_sym("vec"),
              al_sym("cnt"),
              int64_t{0}
            )
          ),
          sexp(al_sym("tailcall"), "rt_call_clo_vec", al_sym("clo"), al_sym("vec"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_apply_tp",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_apply", al_sym("argc"), al_sym("argv"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_caar",
      sexp(sexp(al_sym("p"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_b_car", al_sym("p"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("inner"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
                int64_t{8}
              )
            ),
            sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("inner")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w2"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_b_car", al_sym("inner"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w2"), int64_t{1})),
              int64_t{8}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_cadr",
      sexp(sexp(al_sym("p"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_b_cdr", al_sym("p"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("inner"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
                int64_t{16}
              )
            ),
            sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("inner")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w2"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_b_car", al_sym("inner"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w2"), int64_t{1})),
              int64_t{8}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_cdar",
      sexp(sexp(al_sym("p"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_b_car", al_sym("p"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("inner"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
                int64_t{8}
              )
            ),
            sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("inner")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w2"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_b_cdr", al_sym("inner"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w2"), int64_t{1})),
              int64_t{16}
            )
          )
        )
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 7 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_cddr",
      sexp(sexp(al_sym("p"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_b_cdr", al_sym("p"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("inner"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
                int64_t{16}
              )
            ),
            sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("inner")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w2"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_b_cdr", al_sym("inner"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w2"), int64_t{1})),
              int64_t{16}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_member_slow",
      sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(
            al_sym("is_sb"),
            al_sym("b1"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("is_sb"), sexp(al_sym("call-void"), "rt_w1s_sb_tick")),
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
                al_sym("!="),
                sexp(al_sym("call"), "rt_w1d_key_eq", al_sym("x"), al_sym("hd")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("cur"))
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
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_member",
      sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("xw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("xw"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{3}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                sexp(al_sym("!="), al_sym("tg"), int64_t{7})
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1s_member_slow", al_sym("x"), al_sym("lst"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
                ),
                al_sym("xw")
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("cur")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_assoc_slow",
      sexp(sexp(al_sym("key"), al_sym("val")), sexp(al_sym("alist"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("alist")),
          sexp(
            al_sym("is_sb"),
            al_sym("b1"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("is_sb"), sexp(al_sym("call-void"), "rt_w1s_sb_tick")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("entry"),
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
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("entry")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ek"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("entry")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_w1d_key_eq", al_sym("key"), al_sym("ek")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), al_sym("entry"))
                )
              )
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
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_assoc",
      sexp(sexp(al_sym("key"), al_sym("val")), sexp(al_sym("alist"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{3}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                sexp(al_sym("!="), al_sym("tg"), int64_t{7})
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1s_assoc_slow", al_sym("key"), al_sym("alist"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("alist")))),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}), int64_t{7}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("val->i64"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                    ),
                    al_sym("kw")
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew")))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rev_copy_slow",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("acc_in"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("acc"), al_sym("val"), al_sym("acc_in")),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_sandbox_tick"),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                int64_t{1}
              ),
              sexp(al_sym("call-void"), "rt_sandbox_tick"),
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
                  ),
                  sexp(
                    al_sym("tl"),
                    al_sym("val"),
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
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("acc"))
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
              )
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                  ),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("acc"))
            ),
            sexp(al_sym("tailcall"), "rt_w1s_rev_copy", al_sym("tl"), al_sym("acc"))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rev_copy",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("acc_in"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_w1s_rev_copy_slow", al_sym("lst"), al_sym("acc_in"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
          sexp(al_sym("acc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("acc_in"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("lim"), int64_t{24}),
          sexp(al_sym("tailcall"), "rt_w1s_rev_copy_slow", al_sym("lst"), al_sym("acc_in"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{24}))),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("wp"), al_sym("slim")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("hp-set"), al_sym("wp")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1s_rev_copy_slow",
                  sexp(al_sym("i64->val"), al_sym("cur")),
                  sexp(al_sym("i64->val"), al_sym("acc"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
                ),
                sexp(
                  al_sym("tl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{15}
                  )
                ),
                sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wp")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, int64_t{6152}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{8}, al_sym("hd")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{16}, al_sym("acc")),
              sexp(al_sym("set!"), al_sym("acc"), sexp(al_sym("or"), al_sym("wp"), int64_t{1})),
              sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{24})),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
            )
          ),
          sexp(al_sym("hp-set"), al_sym("wp")),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("acc")))
        )
      )
    )
  );
}

/// Part 4 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fbip_reverse",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c0"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_b_reverse", al_sym("lst"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c1"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{15})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c1"), int64_t{7}),
            sexp(al_sym("ret"), al_sym("lst"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<="), al_sym("ab"), al_sym("ns")),
                  al_sym("ns"),
                  al_sym("ab")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("lo"), al_sym("ne")),
              sexp(al_sym("tailcall"), "rt_w1s_rev_copy", al_sym("lst"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("lo1"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), int64_t{1})),
                sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("ne"), al_sym("lo")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("c0"), al_sym("lo1")), al_sym("span")),
                sexp(al_sym("tailcall"), "rt_w1s_rev_copy", al_sym("lst"), sexp(nullptr))
              ),
              sexp(
                al_sym("store"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), al_sym("c0")),
                int64_t{15},
                sexp(al_sym("i64->ptr"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("c1"), al_sym("lo1")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("d1"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("lst"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("d1"), al_sym("span")),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1s_rev_copy",
                    sexp(al_sym("i64->val"), al_sym("c1")),
                    al_sym("lst")
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{15})
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), al_sym("c1")),
                    int64_t{15},
                    sexp(al_sym("i64->ptr"), al_sym("c0"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("c2"), int64_t{7}),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c1")))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("c2"), al_sym("lo1")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("d2"), int64_t{7}), int64_t{0}),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c1")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("d2"), al_sym("span")),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1s_rev_copy",
                        sexp(al_sym("i64->val"), al_sym("c2")),
                        sexp(al_sym("i64->val"), al_sym("c1"))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("c3"),
                          al_sym("ptr"),
                          sexp(al_sym("load"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{15})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), al_sym("c2")),
                        int64_t{15},
                        sexp(al_sym("i64->ptr"), al_sym("c1"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("ptr->i64"), al_sym("c3")), int64_t{7}),
                        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c2")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("cur"), al_sym("ptr"), al_sym("c3")),
                          sexp(al_sym("acc"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c2")))
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("da"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("ptr->i64"), al_sym("cur")), al_sym("lo1"))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("da"), int64_t{7}), int64_t{0}),
                              sexp(al_sym("ret"), sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("acc"))))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>="), al_sym("da"), al_sym("span")),
                              sexp(
                                al_sym("tailcall"),
                                "rt_w1s_rev_copy",
                                sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("cur"))),
                                sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("acc")))
                              )
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("ca"),
                                  al_sym("ptr"),
                                  sexp(al_sym("load"), al_sym("ptr"), al_sym("cur"), int64_t{15})
                                )
                              ),
                              sexp(al_sym("store"), al_sym("ptr"), al_sym("cur"), int64_t{15}, al_sym("acc")),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("db"),
                                    al_sym("i64"),
                                    sexp(al_sym("-"), sexp(al_sym("ptr->i64"), al_sym("ca")), al_sym("lo1"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("db"), int64_t{7}), int64_t{0}),
                                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("cur"))))
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("u>="), al_sym("db"), al_sym("span")),
                                  sexp(
                                    al_sym("tailcall"),
                                    "rt_w1s_rev_copy",
                                    sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("ca"))),
                                    sexp(al_sym("i64->val"), sexp(al_sym("ptr->i64"), al_sym("cur")))
                                  )
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("cb"),
                                      al_sym("ptr"),
                                      sexp(al_sym("load"), al_sym("ptr"), al_sym("ca"), int64_t{15})
                                    )
                                  ),
                                  sexp(al_sym("store"), al_sym("ptr"), al_sym("ca"), int64_t{15}, al_sym("cur")),
                                  sexp(al_sym("set!"), al_sym("acc"), al_sym("ca")),
                                  sexp(al_sym("set!"), al_sym("cur"), al_sym("cb"))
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
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wv"), int64_t{5}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                int64_t{248}
              ),
              int64_t{104}
            ),
            sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("ab"), al_sym("ns")),
                  al_sym("ab"),
                  al_sym("ns")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>="), al_sym("lo"), al_sym("ne")),
                sexp(
                  al_sym("u>="),
                  sexp(al_sym("-"), al_sym("obj"), al_sym("lo")),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("lo"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                    ),
                    sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                    sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1s_fbip_vec_set_old",
                    al_sym("v"),
                    al_sym("idx"),
                    al_sym("val_v")
                  )
                ),
                sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("v"), al_sym("idx"), al_sym("val_v"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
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
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                al_sym("i"),
                int64_t{8},
                int64_t{16},
                al_sym("val_v")
              ),
              sexp(al_sym("ret"), al_sym("v"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fbip_vec_set_old",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("obj"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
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
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              ),
              sexp(
                al_sym("ow"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("otg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ow"), int64_t{7})),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("otg"), int64_t{1}), int64_t{6}),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("ow"), al_sym("otg")), al_sym("ns")),
                  sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  al_sym("val_v")
                ),
                sexp(al_sym("ret"), al_sym("v"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              al_sym("slot"),
              sexp(al_sym("val->i64"), al_sym("val_v"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: compact `rt_apply_list_plain`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_apply_list_plain",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("args"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cw"), int64_t{7}), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_notfn"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("cur"), al_sym("val"), al_sym("args"))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
              int64_t{1}
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cnt"), int64_t{1031}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("nm"), al_sym("val"), sexp(al_sym("call"), "rt_clo_name", al_sym("clo"))),
                  sexp(
                    al_sym("m1"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_str_append2",
                      sexp(al_sym("data"), "rt_d_w1s_ap_pre"),
                      al_sym("nm")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m1"),
                    sexp(al_sym("data"), "rt_d_w1s_ap_post")
                  )
                ),
                sexp(al_sym("ret"), sexp(nullptr))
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
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_err_expects",
                sexp(al_sym("data"), "rt_d_ef_aplist"),
                sexp(al_sym("val->i64"), al_sym("cur"))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("cnt"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("arity"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("arity"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("arity"), al_sym("cnt"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("buf_i"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69800})
                    ),
                    sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf_i"))),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("args")),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      al_sym("buf"),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0},
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                        ),
                        int64_t{8}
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
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(al_sym("tailcall"), "rt_call_clo", al_sym("clo"), al_sym("cnt"), al_sym("buf_i"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("cnt"), int64_t{8}))
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(
                al_sym("vec"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              ),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("cnt")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                  ),
                  sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("args")))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    al_sym("dst"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("c"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("args")),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                      sexp(al_sym("*"), al_sym("i"), int64_t{8})
                    ),
                    sexp(
                      al_sym("val->i64"),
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
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_call_clo_vec", al_sym("clo"), al_sym("vec"))
          )
        )
      )
    )
  );
}

/// Assembles the hof-routines Alien-S v2 routine bundle by appending its 5 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_hof_routines() {
  return al_append(al_append(al_append(al_append(xa_air_rt_w1s_hof_routines_part_01(), xa_air_rt_w1s_hof_routines_part_02()), xa_air_rt_w1s_hof_routines_part_03()), xa_air_rt_w1s_hof_routines_part_04()), xa_air_rt_w1s_hof_routines_part_05());
}

/// Part 1 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_proc_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_proc_lock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_proc_lock"))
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
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_proc_unlock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_proc_lock")),
        int64_t{0},
        int64_t{0}
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_proc_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_proc_spawn",
      sexp(sexp(al_sym("argv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{16}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("argv")), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_pair"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("av_stk"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2064}))
          ),
          sexp(
            al_sym("av_buf"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_argv_build", al_sym("argv"), al_sym("av_stk"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("slot_idx"), al_sym("i64"), int64_t{-1}),
            sexp(al_sym("handle_i"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_proc_tab"))
          ),
          sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{64}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{5}))
                    ),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("slot_idx"), al_sym("i")),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("slot_idx"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_full")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("gp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_proc_generation"))
              ),
              sexp(
                al_sym("gen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("gen"), int64_t{281474976710655LL}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_full")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
            sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{0}, al_sym("gen")),
            sexp(
              al_sym("set!"),
              al_sym("handle_i"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{6}), al_sym("slot_idx"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{-1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{-1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{-1})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p_in"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("p_out"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("r1"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p_in"), int64_t{524288})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("r1"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
                  ),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r2"),
                  al_sym("i64"),
                  sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p_out"), int64_t{524288})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("r2"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("close"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("p_in")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("close"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("p_in")),
                        int64_t{4}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
                    ),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("in_rd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("p_in")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("in_wr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("p_in")),
                      int64_t{4}
                    )
                  )
                ),
                sexp(
                  al_sym("out_rd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("p_out")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("out_wr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("p_out")),
                      int64_t{4}
                    )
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
                al_sym("impl"),
                sexp(
                  al_sym("darwin"),
                  sexp(
                    al_sym("set!"),
                    al_sym("pid"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_spawn_exec_search",
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("av_buf")),
                        int64_t{0}
                      ),
                      al_sym("av_buf"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
                        int64_t{0}
                      ),
                      al_sym("in_rd"),
                      al_sym("out_wr"),
                      int64_t{-1}
                    )
                  )
                ),
                sexp(al_sym("portable"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
                  sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
                    ),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cmd0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("av_buf")),
                        int64_t{0}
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
                    ),
                    sexp(
                      al_sym("pbuf"),
                      al_sym("i64"),
                      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_sig_dfl_child"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("in_rd"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{0}, int64_t{2}, int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("in_rd"), int64_t{0}, int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("out_wr"), int64_t{1}),
                    sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{1}, int64_t{2}, int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("dup3"), al_sym("out_wr"), int64_t{1}, int64_t{0})
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_rd")),
                  sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_wr")),
                  sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_rd")),
                  sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_wr")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("clen"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("clen"), int64_t{480}),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                              al_sym("clen")
                            )
                          ),
                          int64_t{0}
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
                              sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                              al_sym("clen")
                            )
                          ),
                          int64_t{47}
                        ),
                        sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
                      ),
                      sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("execve"),
                        al_sym("cmd0"),
                        al_sym("av_buf"),
                        al_sym("envp")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1s_exec_try_pfx",
                            sexp(al_sym("data"), "rt_d_w1s_usrbin"),
                            al_sym("cmd0"),
                            al_sym("pbuf"),
                            al_sym("av_buf"),
                            al_sym("envp")
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1s_exec_try_pfx",
                            sexp(al_sym("data"), "rt_d_w1s_bin"),
                            al_sym("cmd0"),
                            al_sym("pbuf"),
                            al_sym("av_buf"),
                            al_sym("envp")
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1s_exec_try_pfx",
                            sexp(al_sym("data"), "rt_d_w1s_usrlocbin"),
                            al_sym("cmd0"),
                            al_sym("pbuf"),
                            al_sym("av_buf"),
                            al_sym("envp")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_write_cstr",
                      int64_t{2},
                      sexp(al_sym("data"), "rt_d_w1s_pspawn_pre")
                    ),
                    sexp(al_sym("call-void"), "rt_write_all", int64_t{2}, al_sym("cmd0"), al_sym("clen")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_cstr",
                        int64_t{2},
                        sexp(al_sym("data"), "rt_d_w1s_sexec_post2")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_cstr",
                        int64_t{2},
                        sexp(al_sym("data"), "rt_d_w1s_sexec_post")
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
                    sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
              sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("slot_idx"), int64_t{5}))
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("pid")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, al_sym("in_wr")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, al_sym("out_rd")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, al_sym("handle_i"))
              ),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("handle_i"), int64_t{3}))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_proc_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_proc_write",
      sexp(sexp(al_sym("h"), al_sym("val")), sexp(al_sym("data"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{16}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h"))),
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("data")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{64}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_proc_tab"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("hi"), int64_t{63}), int64_t{5})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dw"), int64_t{7}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    al_sym("hi")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("old_fd"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{-1}),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("old_fd"))
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                al_sym("hi")
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dupfd"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{1030}, int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("dupfd"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("dw"), int64_t{2})),
                    sexp(
                      al_sym("slen"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                    ),
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_write_all_chk",
                        al_sym("dupfd"),
                        sexp(al_sym("+"), al_sym("so"), int64_t{16}),
                        al_sym("slen")
                      )
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("dupfd")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_proc_read_line",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{16}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{64}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_proc_tab"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("hi"), int64_t{63}), int64_t{5})
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                al_sym("hi")
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("fd"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_rl_toolarge")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dupfd"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{1030}, int64_t{0})
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("dupfd"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("dupfd"), int64_t{1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("line"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w1s_fd_read_line", al_sym("dupfd"), al_sym("hi"))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("dupfd")),
                    sexp(al_sym("ret"), al_sym("line"))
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

/// Part 4 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_proc_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_proc_wait",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{16}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{64}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_proc_tab"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("hi"), int64_t{63}), int64_t{5})
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                al_sym("hi")
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_proc_handle")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pid"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("in_w"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("out_raw"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                ),
                sexp(
                  al_sym("out_r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("out_raw"), int64_t{0}),
                    int64_t{-1},
                    sexp(al_sym("and"), al_sym("out_raw"), int64_t{2147483647})
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{-1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{-1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{-1}),
              sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("in_w"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_w"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wst"),
                    al_sym("i64"),
                    sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                  ),
                  sexp(al_sym("wrc"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("reaped"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wst")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("out_r"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dbuf"),
                        al_sym("i64"),
                        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2048}))
                      ),
                      sexp(al_sym("pfd"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
                      sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                      sexp(al_sym("poll_ms"), al_sym("i64"), int64_t{5})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                      sexp(
                        al_sym("set!"),
                        al_sym("wrc"),
                        sexp(
                          al_sym("sys"),
                          al_sym("wait4"),
                          al_sym("pid"),
                          al_sym("wst"),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("wrc"), int64_t{-4}),
                        sexp(al_sym("continue"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("wrc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("reaped"), int64_t{1}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        al_sym("pfd"),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("out_r"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("pfd"),
                        int64_t{4},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("pfd"),
                        int64_t{6},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("ts"),
                        int64_t{8},
                        sexp(al_sym("*"), al_sym("poll_ms"), int64_t{1000000})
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
                              sexp(al_sym("ptr->i64"), al_sym("pfd")),
                              int64_t{1},
                              sexp(al_sym("ptr->i64"), al_sym("ts")),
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
                        sexp(al_sym("if"), sexp(al_sym("<"), al_sym("prc"), int64_t{0}), sexp(al_sym("break"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("poll_ms"), int64_t{50}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("poll_ms"),
                                  sexp(al_sym("+"), al_sym("poll_ms"), al_sym("poll_ms"))
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym(">"), al_sym("poll_ms"), int64_t{50}),
                                  sexp(al_sym("set!"), al_sym("poll_ms"), int64_t{50})
                                )
                              )
                            ),
                            sexp(al_sym("continue"))
                          )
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
                                  al_sym("sext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i16"), al_sym("pfd"), int64_t{6})
                                ),
                                int64_t{65535}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rev"), int64_t{1}), int64_t{0}),
                            sexp(al_sym("break"))
                          ),
                          sexp(al_sym("set!"), al_sym("poll_ms"), int64_t{5}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("rc"),
                                al_sym("i64"),
                                sexp(al_sym("sys"), al_sym("read"), al_sym("out_r"), al_sym("dbuf"), int64_t{2048})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                              sexp(al_sym("continue"))
                            ),
                            sexp(al_sym("if"), sexp(al_sym("<="), al_sym("rc"), int64_t{0}), sexp(al_sym("break")))
                          )
                        )
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_r"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("reaped"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                    sexp(
                      al_sym("set!"),
                      al_sym("wrc"),
                      sexp(
                        al_sym("sys"),
                        al_sym("wait4"),
                        al_sym("pid"),
                        al_sym("wst"),
                        int64_t{0},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("wrc"), int64_t{-4}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{0}),
                sexp(al_sym("call-void"), "rt_w1s_proc_unlock"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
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
                      al_sym("status"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
                        ),
                        int64_t{65535}
                      )
                    ),
                    sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("and"), al_sym("status"), int64_t{127})),
                    sexp(
                      al_sym("code"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("status"), int64_t{8}), int64_t{255}),
                        sexp(al_sym("+"), int64_t{128}, al_sym("sig"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("code"), int64_t{3}))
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

/// Assembles the proc-routines Alien-S v2 routine bundle by appending its 4 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_proc_routines() {
  return al_append(al_append(al_append(xa_air_rt_w1s_proc_routines_part_01(), xa_air_rt_w1s_proc_routines_part_02()), xa_air_rt_w1s_proc_routines_part_03()), xa_air_rt_w1s_proc_routines_part_04());
}

/// Part 1 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 10 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_file_arg",
      sexp(sexp(al_sym("path_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("path_cstr"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_read_file", al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_aln_file_arg",
      sexp(sexp(al_sym("path_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("path_cstr"))
          ),
          sexp(al_sym("src"), al_sym("val"), sexp(al_sym("call"), "rt_b_read_file", al_sym("p")))
        ),
        sexp(al_sym("tailcall"), "rt_parse_lisp", al_sym("src"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_aln_manifest_val",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("content"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_read_file", al_sym("path"))
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base"))),
              sexp(al_sym("eol"), al_sym("i64"), al_sym("pos"))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("eol"), al_sym("slen")),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), al_sym("eol"))
                  ),
                  int64_t{10}
                )
              ),
              sexp(al_sym("set!"), al_sym("eol"), sexp(al_sym("+"), al_sym("eol"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ls"), al_sym("i64"), al_sym("pos")),
                sexp(al_sym("le"), al_sym("i64"), al_sym("eol"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("pos"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("eol"), al_sym("slen")),
                  sexp(al_sym("+"), al_sym("eol"), int64_t{1}),
                  al_sym("eol")
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("ls"), al_sym("le")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), al_sym("ls"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                      sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                      sexp(al_sym("=="), al_sym("c"), int64_t{13})
                    ),
                    sexp(al_sym("set!"), al_sym("ls"), sexp(al_sym("+"), al_sym("ls"), int64_t{1})),
                    sexp(al_sym("break"))
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("le"), al_sym("ls")),
                sexp(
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
                          al_sym("bp"),
                          sexp(al_sym("-"), al_sym("le"), int64_t{1})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                      sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                      sexp(al_sym("=="), al_sym("c"), int64_t{13})
                    ),
                    sexp(al_sym("set!"), al_sym("le"), sexp(al_sym("-"), al_sym("le"), int64_t{1})),
                    sexp(al_sym("break"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("ls"), al_sym("le")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), al_sym("ls"))
                    ),
                    int64_t{35}
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("fname"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_b_substring",
                        al_sym("content"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ls"), int64_t{3})),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("le"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("fsrc"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_read_file", al_sym("fname"))
                    ),
                    sexp(
                      al_sym("forms"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_parse_lisp", al_sym("fsrc"))
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{7}),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("pobj"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("forms")), int64_t{1})
                        ),
                        sexp(
                          al_sym("hd"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("pobj")),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("tl"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("pobj")),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("forms"), al_sym("tl")),
                      sexp(
                        al_sym("set!"),
                        al_sym("acc"),
                        sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("acc"))
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_reverse", al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_aln_manifest",
      sexp(sexp(al_sym("path_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("path_cstr"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_cli_aln_manifest_val", al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_cstr_eq_str",
      sexp(sexp(al_sym("cstr"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cstr"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sobj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sobj")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sobj"), int64_t{16}))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cstr"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cc"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("cp"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("cc"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("cp"), al_sym("slen"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_validate_u64",
      sexp(sexp(al_sym("val_cstr"), al_sym("i64")), sexp(al_sym("max_v"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("val_cstr"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("val_cstr"))),
          sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("n"))
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("c"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("c"), int64_t{48}),
                sexp(al_sym(">"), al_sym("c"), int64_t{57})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{18}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("acc"), int64_t{10}),
                sexp(al_sym("-"), al_sym("c"), int64_t{48})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("acc"), al_sym("max_v"))
          ),
          sexp(al_sym("ret"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_validate_int",
      sexp(sexp(al_sym("val_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("val_cstr"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("val_cstr"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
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
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
              sexp(al_sym("=="), al_sym("c0"), int64_t{43})
            ),
            sexp(al_sym("set!"), al_sym("i"), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("start"), al_sym("i64"), al_sym("i"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("p"), al_sym("i"))
                  )
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("c"), int64_t{0}), sexp(al_sym("break"))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("c"), int64_t{48}),
                  sexp(al_sym(">"), al_sym("c"), int64_t{57})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("i"), al_sym("start")),
            sexp(al_sym("ret"), int64_t{1}),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_vcf_die_missing",
      sexp(sexp(al_sym("flag_cstr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_err")
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_miss")
      ),
      sexp(al_sym("call-void"), "rt_prof_write_cstr_raw", int64_t{2}, al_sym("flag_cstr")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_miss2")
      ),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{2}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_vcf_die_invalid",
      sexp(
        sexp(al_sym("flag_cstr"), al_sym("i64")),
        sexp(al_sym("val_cstr"), al_sym("i64")),
        sexp(al_sym("detail"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_err")
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_inv")
      ),
      sexp(al_sym("call-void"), "rt_prof_write_cstr_raw", int64_t{2}, al_sym("val_cstr")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_inv2")
      ),
      sexp(al_sym("call-void"), "rt_prof_write_cstr_raw", int64_t{2}, al_sym("flag_cstr")),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("detail")),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{2}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_vcf_die_unknown",
      sexp(sexp(al_sym("flag_cstr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_err")
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_unk")
      ),
      sexp(al_sym("call-void"), "rt_prof_write_cstr_raw", int64_t{2}, al_sym("flag_cstr")),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_w1s_vcf_unk2")
      ),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{2}),
      sexp(al_sym("ret"))
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_cstr_in_words",
      sexp(sexp(al_sym("cstr"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cstr"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sobj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sobj")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sobj"), int64_t{16}))
          ),
          sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cstr"))),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("start"), al_sym("i64"), al_sym("pos"))),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                  ),
                  int64_t{32}
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("tlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("pos"), al_sym("start"))),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("tlen"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("tlen")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("cp"), al_sym("j"))
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("sp"),
                            sexp(al_sym("+"), al_sym("start"), al_sym("j"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("cp"), al_sym("tlen"))
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_is_val_flag",
      sexp(sexp(al_sym("arg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_cli_cstr_in_words",
        al_sym("arg"),
        sexp(al_sym("data"), "rt_d_w1s_val_flags")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_is_bool_flag",
      sexp(sexp(al_sym("arg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_cli_cstr_in_words",
        al_sym("arg"),
        sexp(al_sym("data"), "rt_d_w1s_bool_flags")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_validate_flags",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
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
            al_sym("argv"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{1})
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("argv"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arg"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("argv")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("arg"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_cli_cstr_eq_str",
                  al_sym("arg"),
                  sexp(al_sym("data"), "rt_d_w1s_fl_dd")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_cli_cstr_eq_str",
                    al_sym("arg"),
                    sexp(al_sym("data"), "rt_d_w1s_fl_gcsz")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_cli_cstr_eq_str",
                    al_sym("arg"),
                    sexp(al_sym("data"), "rt_d_w1s_fl_gcth")
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("i"), al_sym("argc")),
                  sexp(al_sym("call-void"), "rt_cli_vcf_die_missing", al_sym("arg"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("argv")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_cli_validate_u64", al_sym("v"), int64_t{4294967296LL}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      al_sym("arg"),
                      al_sym("v"),
                      sexp(al_sym("data"), "rt_d_w1s_vcf_invgc")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_cli_cstr_eq_str",
                  al_sym("arg"),
                  sexp(al_sym("data"), "rt_d_w1s_fl_s")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("i"), al_sym("argc")),
                  sexp(al_sym("call-void"), "rt_cli_vcf_die_missing", al_sym("arg"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("argv")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_cli_validate_u64", al_sym("v"), int64_t{1099511627776LL}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      al_sym("arg"),
                      al_sym("v"),
                      sexp(al_sym("data"), "rt_d_w1s_vcf_invs")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_cli_cstr_eq_str",
                  al_sym("arg"),
                  sexp(al_sym("data"), "rt_d_w1s_fl_bench")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("i"), al_sym("argc")),
                  sexp(al_sym("call-void"), "rt_cli_vcf_die_missing", al_sym("arg"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("argv")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_cli_validate_u64", al_sym("v"), int64_t{4294967295LL}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      al_sym("arg"),
                      al_sym("v"),
                      sexp(al_sym("data"), "rt_d_w1s_vcf_invb")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_cli_cstr_eq_str",
                  al_sym("arg"),
                  sexp(al_sym("data"), "rt_d_w1s_fl_intarg")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("i"), al_sym("argc")),
                  sexp(al_sym("call-void"), "rt_cli_vcf_die_missing", al_sym("arg"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("argv")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("call"), "rt_cli_validate_int", al_sym("v")), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      al_sym("arg"),
                      al_sym("v"),
                      sexp(al_sym("data"), "rt_d_w1s_vcf_invint")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_cli_is_val_flag", al_sym("arg")),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("i"), al_sym("argc")),
                  sexp(al_sym("call-void"), "rt_cli_vcf_die_missing", al_sym("arg"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_cli_is_bool_flag", al_sym("arg")),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(al_sym("continue"))
              )
            ),
            sexp(al_sym("call-void"), "rt_cli_vcf_die_unknown", al_sym("arg")),
            sexp(al_sym("break"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_repl_cstr_eq",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("a"))),
          sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("b"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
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
                  sexp(al_sym("load"), al_sym("i8"), al_sym("pa"), al_sym("i"))
                )
              ),
              sexp(
                al_sym("cb"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("pb"), al_sym("i"))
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
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_repl_readline",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("line_buf"), al_sym("i64")),
        sexp(al_sym("in_buf"), al_sym("i64")),
        sexp(al_sym("st_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("line_buf"))),
          sexp(al_sym("ip"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("in_buf"))),
          sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("st_ptr"))),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("got"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pos"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
              ),
              sexp(
                al_sym("end_i"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
              ),
              sexp(al_sym("ch"), al_sym("i64"), int64_t{-1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("end_i")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("ch"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("ip"), al_sym("pos"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sp"),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("pos"), int64_t{1})
                )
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
                      sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("in_buf"), int64_t{65536})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(al_sym("if"), sexp(al_sym("<="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("rc")),
                  sexp(
                    al_sym("set!"),
                    al_sym("ch"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ip"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{1}),
                  sexp(al_sym("break"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ch"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("got"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-1}),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ch"), int64_t{10}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("n"), int64_t{65534}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("lp"),
                  al_sym("n"),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("ch"))
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("lp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{1})
                )
              ),
              int64_t{13}
            )
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("lp"),
          al_sym("n"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    )
  );
}

/// Part 4 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_run_repl",
      sexp(
        sexp(al_sym("init_cstr"), al_sym("i64")),
        sexp(al_sym("step_cstr"), al_sym("i64")),
        sexp(al_sym("reply_cstr"), al_sym("i64")),
        sexp(al_sym("tsep_cstr"), al_sym("i64")),
        sexp(al_sym("sfile_cstr"), al_sym("i64")),
        sexp(al_sym("raw_flag"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("etab"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_exports_table"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("init_cstr"), int64_t{0}),
            sexp(al_sym("=="), al_sym("step_cstr"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_bad_call")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("init_clo"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_find_export", al_sym("etab"), al_sym("init_cstr"))
            ),
            sexp(
              al_sym("step_clo"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_find_export", al_sym("etab"), al_sym("step_cstr"))
            ),
            sexp(
              al_sym("reply_clo"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("reply_cstr"), int64_t{0}),
                sexp(al_sym("call"), "rt_find_export", al_sym("etab"), al_sym("reply_cstr")),
                sexp(nullptr)
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("init_clo")), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("step_clo")), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("reply_cstr"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("reply_clo")), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_bad_call")),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("state"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_apply_list", al_sym("init_clo"), sexp(nullptr))
              ),
              sexp(al_sym("fd"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sfile_cstr"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("fd"),
                  sexp(
                    al_sym("sys"),
                    al_sym("openat"),
                    int64_t{-100},
                    al_sym("sfile_cstr"),
                    int64_t{524288},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                  sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_w1s_io_err"), sexp(al_sym("ret")))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("line_buf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
                ),
                sexp(
                  al_sym("turn_buf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{1048576}, int64_t{0})
                ),
                sexp(
                  al_sym("in_buf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
                ),
                sexp(
                  al_sym("rb_st_addr"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                ),
                sexp(al_sym("turn_num"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("eof_flag"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("line_buf"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("turn_buf"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("in_buf"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("line_buf"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("line_buf"), int64_t{65536})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("turn_buf"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("turn_buf"), int64_t{1048576})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("in_buf"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("in_buf"), int64_t{65536})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sfile_cstr"), int64_t{0}),
                      sexp(al_sym(">="), al_sym("fd"), int64_t{0})
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("rb_st_addr")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("rb_st_addr")),
                int64_t{8},
                int64_t{0}
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("eof_flag"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tlen"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("tsep_cstr"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("rlen"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_cli_repl_readline",
                              al_sym("fd"),
                              al_sym("line_buf"),
                              al_sym("in_buf"),
                              al_sym("rb_st_addr")
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("eof_flag"), int64_t{1}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("call"), "rt_cli_repl_cstr_eq", al_sym("line_buf"), al_sym("tsep_cstr")),
                            int64_t{0}
                          ),
                          sexp(al_sym("break"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("tlen"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("tlen"), int64_t{1048570}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("turn_buf")),
                                al_sym("tlen"),
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{10})
                              ),
                              sexp(al_sym("set!"), al_sym("tlen"), sexp(al_sym("+"), al_sym("tlen"), int64_t{1}))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">"), al_sym("rlen"), int64_t{0}),
                            sexp(al_sym("<"), sexp(al_sym("+"), al_sym("tlen"), al_sym("rlen")), int64_t{1048570})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("memcpy"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("turn_buf"), al_sym("tlen"))),
                              sexp(al_sym("i64->ptr"), al_sym("line_buf")),
                              al_sym("rlen")
                            ),
                            sexp(al_sym("set!"), al_sym("tlen"), sexp(al_sym("+"), al_sym("tlen"), al_sym("rlen")))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("rlen"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_cli_repl_readline",
                            al_sym("fd"),
                            al_sym("line_buf"),
                            al_sym("in_buf"),
                            al_sym("rb_st_addr")
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("<"), al_sym("rlen"), int64_t{0}), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("rlen"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("memcpy"),
                            sexp(al_sym("i64->ptr"), al_sym("turn_buf")),
                            sexp(al_sym("i64->ptr"), al_sym("line_buf")),
                            al_sym("rlen")
                          ),
                          sexp(al_sym("set!"), al_sym("tlen"), al_sym("rlen"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("eof_flag"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("tlen"), int64_t{0})
                    ),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("turn_buf"))),
                      sexp(al_sym("s"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("e"), al_sym("i64"), al_sym("tlen"))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("s"), al_sym("e")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("c"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("tp"), al_sym("s"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{13})
                          ),
                          sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1})),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("e"), al_sym("s")),
                      sexp(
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
                                al_sym("tp"),
                                sexp(al_sym("-"), al_sym("e"), int64_t{1})
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{13})
                          ),
                          sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("-"), al_sym("e"), int64_t{1})),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("s"), al_sym("e")),
                      sexp(al_sym("continue"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("tsep_cstr"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("tp"), al_sym("s"))
                          ),
                          int64_t{35}
                        )
                      ),
                      sexp(al_sym("continue"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("-"), al_sym("e"), al_sym("s")), int64_t{4}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("c0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("tp"), al_sym("s"))
                              ),
                              int64_t{32}
                            )
                          ),
                          sexp(
                            al_sym("c1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  al_sym("tp"),
                                  sexp(al_sym("+"), al_sym("s"), int64_t{1})
                                )
                              ),
                              int64_t{32}
                            )
                          ),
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
                                  al_sym("tp"),
                                  sexp(al_sym("+"), al_sym("s"), int64_t{2})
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
                                  al_sym("tp"),
                                  sexp(al_sym("+"), al_sym("s"), int64_t{3})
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
                            sexp(al_sym("=="), al_sym("c2"), int64_t{105}),
                            sexp(al_sym("=="), al_sym("c3"), int64_t{116}),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), al_sym("c0"), int64_t{113}),
                                sexp(al_sym("=="), al_sym("c1"), int64_t{117})
                              ),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), al_sym("c0"), int64_t{101}),
                                sexp(al_sym("=="), al_sym("c1"), int64_t{120})
                              )
                            )
                          ),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("tstr"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_w1s_str_from_buf",
                            sexp(al_sym("+"), al_sym("turn_buf"), al_sym("s")),
                            sexp(al_sym("-"), al_sym("e"), al_sym("s"))
                          )
                        ),
                        sexp(
                          al_sym("a1"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_b_cons", al_sym("state"), sexp(nullptr))
                        ),
                        sexp(
                          al_sym("a2"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_b_cons", al_sym("tstr"), al_sym("a1"))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("state"),
                        sexp(al_sym("call"), "rt_apply_list", al_sym("step_clo"), al_sym("a2"))
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("outv"),
                            al_sym("val"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("reply_cstr"), int64_t{0}),
                              sexp(
                                al_sym("call"),
                                "rt_apply_list",
                                al_sym("reply_clo"),
                                sexp(al_sym("call"), "rt_b_cons", al_sym("state"), sexp(nullptr))
                              ),
                              al_sym("state")
                            )
                          ),
                          sexp(
                            al_sym("outs"),
                            al_sym("val"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("outv")), int64_t{7}),
                                int64_t{2}
                              ),
                              al_sym("outv"),
                              sexp(al_sym("call"), "rt_b_format_sexp", al_sym("outv"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("turn_num"),
                          sexp(al_sym("+"), al_sym("turn_num"), int64_t{1})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("raw_flag"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("outs")),
                            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, sexp(al_sym("data"), "rt_d_nl"))
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("call-void"),
                              "rt_write_cstr",
                              int64_t{1},
                              sexp(al_sym("data"), "rt_d_w1s_turn_h1")
                            ),
                            sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{1}, al_sym("turn_num")),
                            sexp(
                              al_sym("call-void"),
                              "rt_write_cstr",
                              int64_t{1},
                              sexp(al_sym("data"), "rt_d_w1s_turn_h2")
                            ),
                            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("outs")),
                            sexp(
                              al_sym("call-void"),
                              "rt_write_cstr",
                              int64_t{1},
                              sexp(al_sym("data"), "rt_d_w1s_turn_e1")
                            ),
                            sexp(al_sym("call-void"), "rt_prof_write_u64", int64_t{1}, al_sym("turn_num")),
                            sexp(
                              al_sym("call-void"),
                              "rt_write_cstr",
                              int64_t{1},
                              sexp(al_sym("data"), "rt_d_w1s_turn_h2")
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("line_buf"), int64_t{65536}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("turn_buf"), int64_t{1048576}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("in_buf"), int64_t{65536}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("sfile_cstr"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("fd"), int64_t{0})
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_no_comp_daemon",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_bad_call")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_run_comp_daemon",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("etab"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_exports_table")),
          sexp(
            al_sym("pfx_clo"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_find_export",
              al_sym("etab"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1s_dmn_pfx")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("comp_clo"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_find_export",
              al_sym("etab"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1s_dmn_comp")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("pfx_clo")), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("comp_clo")), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_bad_call")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pfx"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_apply_list", al_sym("pfx_clo"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_helper_reap", int64_t{100}),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("line"), al_sym("val"), sexp(al_sym("call"), "rt_b_read_line"))),
              sexp(al_sym("call-void"), "rt_w1s_helper_reap", int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("line")), int64_t{7}),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("lobj"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("line")), int64_t{2})
                  ),
                  sexp(
                    al_sym("slen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lobj")),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("slen"), int64_t{0}),
                  sexp(al_sym("continue"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("lp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("lobj"), int64_t{16}))
                    ),
                    sexp(
                      al_sym("b0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("lp"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("b0"), int64_t{113}),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("is_man"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("b0"), int64_t{109}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("p1"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("p1"), al_sym("slen")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("c"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("lp"), al_sym("p1"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                            sexp(al_sym("=="), al_sym("c"), int64_t{32})
                          ),
                          sexp(al_sym("break"))
                        ),
                        sexp(al_sym("set!"), al_sym("p1"), sexp(al_sym("+"), al_sym("p1"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("p1"), al_sym("slen")),
                      sexp(al_sym("continue"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("p2"), al_sym("i64"), sexp(al_sym("+"), al_sym("p1"), int64_t{1}))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("p2"), al_sym("slen")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("c"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("lp"), al_sym("p2"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                              sexp(al_sym("=="), al_sym("c"), int64_t{32})
                            ),
                            sexp(al_sym("break"))
                          ),
                          sexp(al_sym("set!"), al_sym("p2"), sexp(al_sym("+"), al_sym("p2"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("p2"), al_sym("slen")),
                        sexp(al_sym("continue"))
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("src_path"),
                            al_sym("val"),
                            sexp(
                              al_sym("call"),
                              "rt_b_substring",
                              al_sym("line"),
                              sexp(
                                al_sym("fix-word"),
                                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("p1"), int64_t{1}), int64_t{3})
                              ),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p2"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("out_path"),
                            al_sym("val"),
                            sexp(
                              al_sym("call"),
                              "rt_b_substring",
                              al_sym("line"),
                              sexp(
                                al_sym("fix-word"),
                                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("p2"), int64_t{1}), int64_t{3})
                              ),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("forms"),
                            al_sym("val"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("is_man"), int64_t{0}),
                              sexp(al_sym("call"), "rt_cli_aln_manifest_val", al_sym("src_path")),
                              sexp(
                                al_sym("call"),
                                "rt_parse_lisp",
                                sexp(al_sym("call"), "rt_b_read_file", al_sym("src_path"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("a1"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("pfx"), sexp(nullptr))
                          ),
                          sexp(
                            al_sym("a2"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("forms"), al_sym("a1"))
                          ),
                          sexp(
                            al_sym("packed"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_apply_list", al_sym("comp_clo"), al_sym("a2"))
                          ),
                          sexp(
                            al_sym("_w"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_b_write_elf_raw", al_sym("out_path"), al_sym("packed"))
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_write_cstr",
                          int64_t{1},
                          sexp(al_sym("data"), "rt_d_w1s_ok_pfx")
                        ),
                        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("out_path")),
                        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, sexp(al_sym("data"), "rt_d_nl"))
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
      "rt_w1s_hex_decode_chunk",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("nbytes"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nbytes")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("hp"), al_sym("j"))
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
                    al_sym("i8"),
                    al_sym("hp"),
                    sexp(al_sym("+"), al_sym("j"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("l0"), al_sym("i64"), sexp(al_sym("or"), al_sym("c0"), int64_t{32})),
              sexp(al_sym("l1"), al_sym("i64"), sexp(al_sym("or"), al_sym("c1"), int64_t{32})),
              sexp(
                al_sym("h0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("c0"), int64_t{48}),
                    sexp(al_sym("<="), al_sym("c0"), int64_t{57})
                  ),
                  sexp(al_sym("-"), al_sym("c0"), int64_t{48}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("l0"), int64_t{97}),
                      sexp(al_sym("<="), al_sym("l0"), int64_t{102})
                    ),
                    sexp(al_sym("-"), al_sym("l0"), int64_t{87}),
                    int64_t{-1}
                  )
                )
              ),
              sexp(
                al_sym("h1"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("c1"), int64_t{48}),
                    sexp(al_sym("<="), al_sym("c1"), int64_t{57})
                  ),
                  sexp(al_sym("-"), al_sym("c1"), int64_t{48}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("l1"), int64_t{97}),
                      sexp(al_sym("<="), al_sym("l1"), int64_t{102})
                    ),
                    sexp(al_sym("-"), al_sym("l1"), int64_t{87}),
                    int64_t{-1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("h0"), int64_t{0}),
                sexp(al_sym("<"), al_sym("h1"), int64_t{0})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("dp"),
              al_sym("i"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("h0"), int64_t{4}), al_sym("h1"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_write_elf_hex",
      sexp(sexp(al_sym("path"), al_sym("val")), sexp(al_sym("hex_str"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tag"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("hex_str")), int64_t{7})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ho0"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hex_str")), int64_t{2})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ho0")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("slen"), int64_t{1}), int64_t{0}),
              sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1})),
                sexp(
                  al_sym("raw"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("nbytes"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nbytes"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ok"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_hex_decode_chunk",
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hex_str")), int64_t{2}),
                            int64_t{16}
                          )
                        ),
                        al_sym("nbytes"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{2}),
                            int64_t{16}
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                    sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_wr"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_b_bytes_write_file",
                      al_sym("raw"),
                      al_sym("path"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{493}, int64_t{3}))
                    )
                  )
                ),
                sexp(al_sym("ret"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tag"), int64_t{1}),
            sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_not_str"), sexp(al_sym("ret"))),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hex_str"))),
                sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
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
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{2}),
                    sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_not_str"), sexp(al_sym("ret")))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("slen"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("el"), int64_t{2})),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("slen"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("nb"), sexp(al_sym("-"), int64_t{67108864}, al_sym("tot"))),
                        sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
                      ),
                      sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("nb")))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{15}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
                sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("raw"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("tot"), int64_t{0})
                  ),
                  sexp(
                    al_sym("dp0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("raw")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hex_str")))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("p"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("el"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{7})
                      ),
                      sexp(al_sym("sobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("el"), int64_t{2})),
                      sexp(
                        al_sym("nb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sobj")),
                            int64_t{8}
                          ),
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ok"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1s_hex_decode_chunk",
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sobj"), int64_t{16})),
                              al_sym("nb"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp0"), al_sym("off")))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
                        ),
                        sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("nb")))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("p"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{15})
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("_wr"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_b_bytes_write_file",
                        al_sym("raw"),
                        al_sym("path"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{493}, int64_t{3}))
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
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_env_flag1",
      sexp(sexp(al_sym("pfx"), al_sym("val")), sexp(al_sym("plen"), al_sym("i64"))),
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
          sexp(al_sym("ret"), int64_t{0})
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
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ent"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_cli_env_prefix_eq1",
                  al_sym("ent"),
                  al_sym("pfx"),
                  al_sym("plen")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_spawn",
      sexp(
        sexp(al_sym("kind"), al_sym("i64")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
              sexp(al_sym("u>="), al_sym("start"), al_sym("end"))
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("call-void"), "rt_w1s_helper_reap", int64_t{0}),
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
                  int64_t{131072},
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
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("m"), int64_t{65535}), int64_t{-65536})
                ),
                sexp(
                  al_sym("tail"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("+"), al_sym("m"), int64_t{131072}),
                    sexp(al_sym("+"), al_sym("stk"), int64_t{65536})
                  )
                ),
                sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("stk"), int64_t{65464}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("stk"), al_sym("m")),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("m"),
                  sexp(al_sym("-"), al_sym("stk"), al_sym("m"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("tail"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  sexp(al_sym("+"), al_sym("stk"), int64_t{65536}),
                  al_sym("tail")
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("aarch64"),
                  sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("stk"), int64_t{65472}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0},
                sexp(al_sym("sys"), al_sym("getpid"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{8},
                al_sym("kind")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{16},
                al_sym("start")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{24},
                al_sym("end")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pid"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1s_helper_fork", al_sym("sp"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{65536})
                ),
                sexp(al_sym("ret"), al_sym("pid"))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_fork",
      sexp(sexp(al_sym("sp"), al_sym("i64"))),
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
                al_sym("pid"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("clone"),
                  int64_t{256},
                  al_sym("sp"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1s_helper_main")
            ),
            sexp(al_sym("ret"), al_sym("pid"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_reap",
      sexp(sexp(al_sym("wait_ms"), al_sym("i64"))),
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
              sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("waited"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{1000000}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("n"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("wait4"),
                      int64_t{-1},
                      int64_t{0},
                      int64_t{2147483649LL},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                        sexp(al_sym(">="), al_sym("waited"), al_sym("wait_ms"))
                      ),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("nanosleep"),
                      sexp(al_sym("ptr->i64"), al_sym("ts")),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("waited"), sexp(al_sym("+"), al_sym("waited"), int64_t{1}))
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_exit",
      sexp(sexp(al_sym("stk"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{65536}),
          sexp(al_sym("sys-void"), al_sym("exit"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_fault",
      sexp(
        sexp(al_sym("sig"), al_sym("i64")),
        sexp(al_sym("info"), al_sym("i64")),
        sexp(al_sym("uc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pad"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pad"), int64_t{0}, al_sym("sig")),
            sexp(
              al_sym("tailcall"),
              "rt_w1s_helper_exit",
              sexp(al_sym("and"), sexp(al_sym("fp-get")), int64_t{-65536})
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    )
  );
}

/// Part 7 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_helper_main",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
              sexp(al_sym("mb"), al_sym("i64"), sexp(al_sym("+"), sexp(al_sym("fp-get")), int64_t{8})),
              sexp(al_sym("sig"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("set!"),
                  al_sym("mb"),
                  sexp(al_sym("+"), sexp(al_sym("fp-get")), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("sys"),
                  al_sym("close_range"),
                  int64_t{0},
                  int64_t{4294967295LL},
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("fd"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), al_sym("fd"), int64_t{1024}),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(al_sym("set!"), al_sym("fd"), sexp(al_sym("+"), al_sym("fd"), int64_t{1}))
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{0}, int64_t{1}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{8}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{16}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{24}, int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), al_sym("sig"), int64_t{31}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("sig"), int64_t{7}),
                  sexp(al_sym("!="), al_sym("sig"), int64_t{9}),
                  sexp(al_sym("!="), al_sym("sig"), int64_t{11}),
                  sexp(al_sym("!="), al_sym("sig"), int64_t{19})
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("rt_sigaction"),
                  al_sym("sig"),
                  sexp(al_sym("ptr->i64"), al_sym("sa")),
                  int64_t{0},
                  int64_t{8}
                )
              ),
              sexp(al_sym("set!"), al_sym("sig"), sexp(al_sym("+"), al_sym("sig"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("sa"),
              int64_t{0},
              sexp(al_sym("sym-addr"), "rt_w1s_helper_fault")
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sa"), int64_t{8}, int64_t{67108864}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("sa"),
              int64_t{16},
              sexp(al_sym("sym-addr"), "rt_w1s_helper_fault")
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("rt_sigaction"),
              int64_t{11},
              sexp(al_sym("ptr->i64"), al_sym("sa")),
              int64_t{0},
              int64_t{8}
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("rt_sigaction"),
              int64_t{7},
              sexp(al_sym("ptr->i64"), al_sym("sa")),
              int64_t{0},
              int64_t{8}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ppid"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mb")), int64_t{0})
                ),
                sexp(
                  al_sym("kind"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mb")), int64_t{8})
                ),
                sexp(
                  al_sym("p"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mb")), int64_t{16})
                ),
                sexp(
                  al_sym("end"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mb")), int64_t{24})
                ),
                sexp(al_sym("n"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old0"), al_sym("i64")), sexp(al_sym("ok0"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("p"),
                    sexp(al_sym("+"), sexp(al_sym("and"), al_sym("p"), int64_t{-4096}), int64_t{4096})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u<"), al_sym("p"), al_sym("end")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("p"), int64_t{1048575}), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("sys"), al_sym("getppid")), al_sym("ppid"))
                      ),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("p")),
                        int64_t{0},
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{4096}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{100000}),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{20000}),
                      sexp(al_sym("=="), sexp(al_sym("sys"), al_sym("getppid")), al_sym("ppid"))
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("nanosleep"),
                      sexp(al_sym("ptr->i64"), al_sym("ts")),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{2000000}),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("nanosleep"),
                    sexp(al_sym("ptr->i64"), al_sym("ts")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1s_helper_exit",
                sexp(al_sym("and"), al_sym("mb"), int64_t{-65536})
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_init_code_span",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("span"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("sym-addr"), "rt_static_roots_start"),
              sexp(al_sym("sym-addr"), "xa_init_program")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("span"), int64_t{2097152}),
              sexp(al_sym("u<"), al_sym("span"), int64_t{268435456})
            ),
            al_sym("span"),
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_prefault_init",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_init_code_span")),
          sexp(
            al_sym("re"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("span"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
                int64_t{0}
              ),
              al_sym("base")
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_w1s_env_flag1",
              sexp(al_sym("data"), "rt_d_w1s_env_noprefault"),
              int64_t{18}
            ),
            int64_t{0}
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
            sexp(al_sym("start"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), int64_t{524288})),
            sexp(
              al_sym("end0"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("base"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("span"), sexp(al_sym("shr"), al_sym("span"), int64_t{1})),
                  sexp(al_sym("call"), "rt_w1s_nursery_soft0", al_sym("sz"))
                )
              )
            ),
            sexp(
              al_sym("end1"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("end0"), al_sym("re")),
                al_sym("end0"),
                al_sym("re")
              )
            ),
            sexp(
              al_sym("end"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("+"), al_sym("start"), int64_t{67108864}),
                  al_sym("end1")
                ),
                sexp(al_sym("+"), al_sym("start"), int64_t{67108864}),
                al_sym("end1")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("start"), al_sym("end")),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("_pid"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_helper_spawn", int64_t{1}, al_sym("start"), al_sym("end"))
              )
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_prefault_nursery",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), int64_t{4194304}),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_init_code_span"), int64_t{0}),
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
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_w1s_env_flag1",
            sexp(al_sym("data"), "rt_d_w1s_env_noprefault"),
            int64_t{18}
          ),
          int64_t{0}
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
            al_sym("start"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("nursery-start")), int64_t{262144})
          ),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("start"), int64_t{67108864}), al_sym("ne")),
              sexp(al_sym("+"), al_sym("start"), int64_t{67108864}),
              al_sym("ne")
            )
          ),
          sexp(
            al_sym("_pid"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_helper_spawn", int64_t{1}, al_sym("start"), al_sym("end"))
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 8 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_compile_run_p",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
            al_sym("argv"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("argv"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("argv"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  int64_t{0}
                )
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
                    "rt_cli_cstr_eq_str",
                    al_sym("a"),
                    sexp(al_sym("data"), "rt_d_w1s_fl_outelf")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_cli_cstr_eq_str",
                    al_sym("a"),
                    sexp(al_sym("data"), "rt_d_w1s_fl_outhex")
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_exit_detach",
      nullptr,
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
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(
            al_sym("used"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("cur"), al_sym("ns"))
                ),
                sexp(al_sym("-"), al_sym("cur"), al_sym("ns")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<"), al_sym("used"), int64_t{4194304}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_w1s_env_flag1",
            sexp(al_sym("data"), "rt_d_w1s_env_syncexit"),
            int64_t{16}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("_pid"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_helper_spawn", int64_t{2}, int64_t{0}, int64_t{0})
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_emit_result",
      sexp(
        sexp(al_sym("res"), al_sym("val")),
        sexp(al_sym("raw_flag"), al_sym("i64")),
        sexp(al_sym("out_cstr"), al_sym("i64")),
        sexp(al_sym("outelf_cstr"), al_sym("i64")),
        sexp(al_sym("outelfhex_cstr"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("outelf_cstr"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("path"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("outelf_cstr"))
            ),
            sexp(
              al_sym("tg"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("_w"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_write_elf_raw", al_sym("path"), al_sym("res"))
                )
              ),
              sexp(al_sym("call-void"), "rt_w1s_exit_detach"),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_w"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_b_bytes_write_file",
                      al_sym("res"),
                      al_sym("path"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{493}, int64_t{3}))
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1s_exit_detach"),
                sexp(al_sym("ret"))
              ),
              sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_type"), sexp(al_sym("ret")))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("outelfhex_cstr"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("path"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("outelfhex_cstr"))
            )
          ),
          sexp(al_sym("call-void"), "rt_cli_write_elf_hex", al_sym("path"), al_sym("res")),
          sexp(al_sym("call-void"), "rt_w1s_exit_detach"),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("out_cstr"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("path"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("out_cstr"))
            ),
            sexp(
              al_sym("s"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("raw_flag"), int64_t{2}),
                sexp(al_sym("call"), "rt_b_format_program", al_sym("res")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("raw_flag"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
                      int64_t{2}
                    )
                  ),
                  al_sym("res"),
                  sexp(al_sym("call"), "rt_b_format_sexp", al_sym("res"))
                )
              )
            ),
            sexp(
              al_sym("_w"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_b_bytes_write_file",
                al_sym("s"),
                al_sym("path"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{420}, int64_t{3}))
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("raw_flag"), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_format_program", al_sym("res"))
            )
          ),
          sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("s"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("raw_flag"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
              int64_t{2}
            )
          ),
          sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("res")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_format_sexp", al_sym("res"))
              )
            ),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, al_sym("s")),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{1}, sexp(al_sym("data"), "rt_d_nl"))
          )
        )
      )
    )
  );
}

/// Part 9 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: zero-arity CLI `--args` parsers.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_parse_zero_buf",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("st"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("depth"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ne"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(al_sym("!="), al_sym("st"), int64_t{3})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c"), int64_t{59}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("i"))
                      ),
                      int64_t{10}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{32}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{13})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("st"), int64_t{2}),
                  sexp(al_sym("set!"), al_sym("st"), int64_t{3}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("c"), int64_t{41}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("depth"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("st"), int64_t{2})
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ne"), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("c"), int64_t{40}),
                            sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("+"), al_sym("depth"), int64_t{1}))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{40}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("st"), int64_t{1}),
                        sexp(al_sym("set!"), al_sym("depth"), int64_t{1}),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{3}), al_sym("n")),
                          sexp(al_sym("=="), sexp(al_sym("or"), al_sym("c"), int64_t{32}), int64_t{110}),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("p")),
                                  sexp(al_sym("+"), al_sym("i"), int64_t{1})
                                )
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
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("p")),
                                  sexp(al_sym("+"), al_sym("i"), int64_t{2})
                                )
                              ),
                              int64_t{32}
                            ),
                            int64_t{108}
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("st"), int64_t{2}),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{3}))
                        ),
                        sexp(al_sym("set!"), al_sym("st"), int64_t{3})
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
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("st"), int64_t{0}),
            sexp(al_sym("!="), al_sym("st"), int64_t{2})
          ),
          sexp(al_sym("call-void"), "rt_err_arity"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ne"), int64_t{0}),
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
                  al_sym("argv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("k"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("argv"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("k"), al_sym("argc"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_cli_cstr_eq_str",
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("argv"), sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("data"), "rt_d_w1s_fl_call")
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_err_arity")
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_parse_zero_args",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("-"), al_sym("w"), int64_t{2}), int64_t{16})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
              int64_t{8}
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_cli_parse_zero_buf", al_sym("p"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_parse_zero_args_cstr",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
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
        sexp(al_sym("tailcall"), "rt_cli_parse_zero_buf", al_sym("p"), al_sym("n"))
      )
    )
  );
}

/// Part 10 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: compact scalar CLI result emitters.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cli_emit_qstr",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("-"), al_sym("w"), int64_t{2}), int64_t{16})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
              int64_t{8}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          al_sym("fd"),
          sexp(al_sym("data"), "rt_d_quote")
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("i"))
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                sexp(al_sym("=="), al_sym("c"), int64_t{92}),
                sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                sexp(al_sym("=="), al_sym("c"), int64_t{13})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("b"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{92})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                    int64_t{110},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                      int64_t{116},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("c"), int64_t{13}),
                        int64_t{114},
                        al_sym("c")
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), int64_t{2})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("b"),
              sexp(al_sym("-"), al_sym("k"), int64_t{1}),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_write_all",
              al_sym("fd"),
              sexp(al_sym("ptr->i64"), al_sym("b")),
              al_sym("k")
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          al_sym("fd"),
          sexp(al_sym("data"), "rt_d_quote")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_emit_result_scalar",
      sexp(
        sexp(al_sym("res"), al_sym("val")),
        sexp(al_sym("raw_flag"), al_sym("i64")),
        sexp(al_sym("out_cstr"), al_sym("i64")),
        sexp(al_sym("outelf_cstr"), al_sym("i64")),
        sexp(al_sym("outelfhex_cstr"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("res"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7})),
          sexp(
            al_sym("is_elf"),
            al_sym("b1"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("outelf_cstr"), int64_t{0}),
              sexp(al_sym("!="), al_sym("outelfhex_cstr"), int64_t{0})
            )
          ),
          sexp(
            al_sym("path"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("outelf_cstr"), int64_t{0}),
              al_sym("outelf_cstr"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("outelfhex_cstr"), int64_t{0}),
                al_sym("outelfhex_cstr"),
                al_sym("out_cstr")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          al_sym("is_elf"),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{2}),
              sexp(al_sym("call-void"), "rt_err_type")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("outelf_cstr"), int64_t{0}),
                sexp(al_sym("!="), al_sym("outelfhex_cstr"), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("w"), int64_t{2}), int64_t{16})
                  ),
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("vi"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("bad"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("bad"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("vi"), al_sym("n"))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("vi"))
                        )
                      ),
                      sexp(al_sym("lc"), al_sym("i64"), sexp(al_sym("or"), al_sym("c"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("c"), int64_t{48}), int64_t{9}),
                        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("lc"), int64_t{97}), int64_t{5})
                      ),
                      sexp(al_sym("set!"), al_sym("bad"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("vi"), sexp(al_sym("+"), al_sym("vi"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("bad"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_err_type")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("path"), int64_t{0}),
                sexp(
                  al_sym("sys"),
                  al_sym("openat"),
                  int64_t{-100},
                  al_sym("path"),
                  int64_t{524865},
                  sexp(al_sym("if"), al_sym("is_elf"), int64_t{493}, int64_t{420})
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_io"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("outelf_cstr"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_write_cstr", al_sym("fd"), al_sym("res")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("outelfhex_cstr"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("w"), int64_t{2}), int64_t{16})
                  ),
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1})),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("hi"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("i"))
                        )
                      ),
                      sexp(
                        al_sym("v"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<="), al_sym("c"), int64_t{57}),
                          sexp(al_sym("-"), al_sym("c"), int64_t{48}),
                          sexp(al_sym("-"), sexp(al_sym("or"), al_sym("c"), int64_t{32}), int64_t{87})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("shl"), al_sym("v"), int64_t{4})),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          al_sym("b"),
                          int64_t{0},
                          sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("or"), al_sym("hi"), al_sym("v")))
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_write_all",
                          al_sym("fd"),
                          sexp(al_sym("ptr->i64"), al_sym("b")),
                          int64_t{1}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nl"), al_sym("b1"), sexp(al_sym("=="), al_sym("out_cstr"), int64_t{0}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("raw_flag"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("w"), int64_t{7}),
                      sexp(al_sym("call-void"), "rt_err_type")
                    ),
                    sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("=="), int64_t{0}, int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("mb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1}))),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("mb"),
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_write_all",
                            al_sym("fd"),
                            sexp(al_sym("ptr->i64"), al_sym("mb")),
                            int64_t{1}
                          ),
                          sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("-"), int64_t{0}, al_sym("v")))
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_prof_write_u64", al_sym("fd"), al_sym("v"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("w"), int64_t{7}),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_cstr",
                        al_sym("fd"),
                        sexp(al_sym("data"), "rt_d_nil")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
                        sexp(al_sym("call-void"), "rt_write_cstr", al_sym("fd"), sexp(al_sym("data"), "rt_d_t")),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("raw_flag"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("call-void"), "rt_write_cstr", al_sym("fd"), al_sym("res")),
                              sexp(al_sym("set!"), al_sym("nl"), sexp(al_sym("=="), int64_t{0}, int64_t{1}))
                            ),
                            sexp(al_sym("call-void"), "rt_cli_emit_qstr", al_sym("fd"), al_sym("res"))
                          ),
                          sexp(al_sym("call-void"), "rt_err_type")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  al_sym("nl"),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    al_sym("fd"),
                    sexp(al_sym("data"), "rt_d_nl")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            al_sym("is_elf"),
            sexp(al_sym("sys-void"), al_sym("fchmod"), al_sym("fd"), int64_t{493})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("path"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
          )
        )
      )
    )
  );
}

/// Assembles the cli-routines Alien-S v2 routine bundle by appending its 10 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_cli_routines() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_cli_routines_part_01(), xa_air_rt_w1s_cli_routines_part_02()), xa_air_rt_w1s_cli_routines_part_03()), xa_air_rt_w1s_cli_routines_part_04()), xa_air_rt_w1s_cli_routines_part_05()), xa_air_rt_w1s_cli_routines_part_06()), xa_air_rt_w1s_cli_routines_part_07()), xa_air_rt_w1s_cli_routines_part_08()), xa_air_rt_w1s_cli_routines_part_09()), xa_air_rt_w1s_cli_routines_part_10());
}

/// Expose the OS CSPRNG to scripts without relying on a device path or a subprocess.
[[nodiscard]] AlVal xa_air_rt_w1s_entropy_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_sys_random_bytes",
      sexp(sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), int64_t{256}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("buf"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{256}))
            ),
            sexp(al_sym("off"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("off"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("got"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("getrandom"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                    sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("got"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("got"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("got")))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("buf"), al_sym("n"))
          )
        )
      )
    )
  );
}

/// Public export concatenating all Wave 1 System Alien-S v2 routine groups for AIR runtime assembly.
[[nodiscard]] AlVal xa_air_rt_w1s_routines() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_hof_routines(), xa_air_rt_w1s_gc_arena_routines()), xa_air_rt_w1s_os_io_routines()), xa_air_rt_w1s_entropy_routines()), xa_air_rt_w1s_unix_routines()), xa_air_rt_w1s_proc_routines()), xa_air_rt_w1s_lisp_io_routines()), xa_air_rt_w1s_cli_routines()), xa_air_rt_w1s_nursery_routines());
}

