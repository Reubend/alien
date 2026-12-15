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

inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }
template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }

/// Returns M4a core portable runtime static (data ...) forms: formatting tokens, type names, and error messages.
[[nodiscard]] AlVal xa_air_rt_core_data() {
  return sexp(
    sexp(al_sym("data"), "rt_d_err_pfx", "string", "LispError: "),
    sexp(al_sym("data"), "rt_d_bt_hdr", "string", "Backtrace:\n"),
    sexp(al_sym("data"), "rt_d_bt_at", "string", "  at "),
    sexp(al_sym("data"), "rt_d_nl", "string", "\n"),
    sexp(al_sym("data"), "rt_d_sp", "string", " "),
    sexp(al_sym("data"), "rt_d_dot", "string", " . "),
    sexp(al_sym("data"), "rt_d_lparen", "string", "("),
    sexp(al_sym("data"), "rt_d_rparen", "string", ")"),
    sexp(al_sym("data"), "rt_d_vec_open", "string", "#("),
    sexp(al_sym("data"), "rt_d_nil", "string", "nil"),
    sexp(al_sym("data"), "rt_d_t", "string", "t"),
    sexp(
      al_sym("data"),
      "rt_d_sym_t_obj",
      "raw",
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
        int64_t{0}
      )
    ),
    sexp(al_sym("data"), "rt_d_empty", "string", ""),
    sexp(al_sym("data"), "rt_d_quote", "string", "\""),
    sexp(al_sym("data"), "rt_d_esc_q", "string", "\\\""),
    sexp(al_sym("data"), "rt_d_esc_bs", "string", "\\\\"),
    sexp(al_sym("data"), "rt_d_clo_str", "string", "#<fn>"),
    sexp(al_sym("data"), "rt_d_f64_str", "string", "#<f64>"),
    sexp(al_sym("data"), "rt_d_big_str", "string", "#<bigint>"),
    sexp(al_sym("data"), "rt_d_obj_str", "string", "#<obj>"),
    sexp(al_sym("data"), "rt_d_msg_pair", "string", "Expected pair\n"),
    sexp(al_sym("data"), "rt_d_msg_not_num", "string", "Expected integer\n"),
    sexp(al_sym("data"), "rt_d_msg_not_str", "string", "Expected string\n"),
    sexp(al_sym("data"), "rt_d_msg_not_vec", "string", "Expected vector\n"),
    sexp(al_sym("data"), "rt_d_msg_div_zero", "string", "Division by zero\n"),
    sexp(al_sym("data"), "rt_d_msg_oob", "string", "Index out of bounds\n"),
    sexp(
      al_sym("data"),
      "rt_d_msg_str_big",
      "string",
      "String length limit exceeded (limit 67108864 bytes)\n"
    ),
    sexp(al_sym("data"), "rt_d_msg_arity", "string", "Arity mismatch\n"),
    sexp(al_sym("data"), "rt_d_msg_notfn", "string", "Not callable\n"),
    sexp(
      al_sym("data"),
      "rt_d_msg_gc_oom",
      "string",
      "Out of memory: heap size limit exceeded or cannot map more heap\n"
    ),
    sexp(al_sym("data"), "rt_d_msg_stk_ovf", "string", "Stack overflow\n"),
    sexp(al_sym("data"), "rt_d_msg_append_arg", "string", "append expects lists, got "),
    sexp(al_sym("data"), "rt_d_type_nil", "string", "nil"),
    sexp(al_sym("data"), "rt_d_type_int", "string", "integer"),
    sexp(al_sym("data"), "rt_d_type_pair", "string", "pair"),
    sexp(al_sym("data"), "rt_d_type_str", "string", "string"),
    sexp(al_sym("data"), "rt_d_type_sym", "string", "symbol"),
    sexp(al_sym("data"), "rt_d_type_fn", "string", "function"),
    sexp(al_sym("data"), "rt_d_type_obj", "string", "object"),
    sexp(al_sym("data"), "rt_d_type_vec", "string", "vec"),
    sexp(al_sym("data"), "rt_d_type_f32v", "string", "f32-vec"),
    sexp(al_sym("data"), "rt_d_type_i64v", "string", "i64-vec"),
    sexp(al_sym("data"), "rt_d_type_map", "string", "map"),
    sexp(al_sym("data"), "rt_d_type_i32v", "string", "i32-vec"),
    sexp(al_sym("data"), "rt_d_type_slice", "string", "slice"),
    sexp(al_sym("data"), "rt_d_type_strbuf", "string", "strbuf"),
    sexp(al_sym("data"), "rt_d_type_eb", "string", "ext-bytes"),
    sexp(al_sym("data"), "rt_d_type_mb", "string", "mut-bytes"),
    sexp(al_sym("data"), "rt_d_type_f64", "string", "f64"),
    sexp(al_sym("data"), "rt_d_type_u8v", "string", "u8-vec"),
    sexp(al_sym("data"), "rt_d_type_f64v", "string", "f64-vec"),
    sexp(al_sym("data"), "rt_d_type_pid", "string", "pid"),
    sexp(al_sym("data"), "rt_d_type_struct", "string", "struct"),
    sexp(al_sym("data"), "rt_d_msg_user", "string", "Runtime error"),
    sexp(al_sym("data"), "rt_d_msg_error", "string", "error"),
    sexp(al_sym("data"), "rt_d_msg_type", "string", "Runtime type error\n"),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64raw_ovf",
      "string",
      "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ovf",
      "string",
      "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_pair",
      "string",
      "Type error: expected i64, got pair\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_str",
      "string",
      "Type error: expected i64, got string\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_sym",
      "string",
      "Type error: expected i64, got symbol\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_fn",
      "string",
      "Type error: expected i64, got function\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_vec",
      "string",
      "Type error: expected i64, got vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_f32v",
      "string",
      "Type error: expected i64, got f32-vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_i64v",
      "string",
      "Type error: expected i64, got i64-vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_map",
      "string",
      "Type error: expected i64, got map\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_i32v",
      "string",
      "Type error: expected i64, got i32-vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_slice",
      "string",
      "Type error: expected i64, got slice\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_f64",
      "string",
      "Type error: expected i64, got f64\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_u8v",
      "string",
      "Type error: expected i64, got u8-vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_f64v",
      "string",
      "Type error: expected i64, got f64-vec\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_pid",
      "string",
      "Type error: expected i64, got pid\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_struct",
      "string",
      "Type error: expected i64, got struct\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_obj",
      "string",
      "Type error: expected i64, got object\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_nil",
      "string",
      "Type error: expected i64, got nil\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_msg_i64ty_int",
      "string",
      "Type error: expected i64, got integer\n"
    ),
    sexp(al_sym("data"), "rt_d_ar_pfx", "string", "Arity mismatch: "),
    sexp(al_sym("data"), "rt_d_ar_expects", "string", " expects "),
    sexp(al_sym("data"), "rt_d_ar_arg", "string", " argument"),
    sexp(al_sym("data"), "rt_d_ar_s", "string", "s"),
    sexp(al_sym("data"), "rt_d_ar_got", "string", ", got "),
    sexp(al_sym("data"), "rt_d_msg_sb_cap", "string", "Capability violation"),
    sexp(al_sym("data"), "rt_d_msg_fuel", "string", "Sandbox fuel exhausted"),
    sexp(
      al_sym("data"),
      "rt_d_msg_catch_depth",
      "string",
      "Catch-return nesting depth exceeded"
    ),
    sexp(al_sym("data"), "rt_d_efs_sapp", "string", "string-append expects strings, got "),
    sexp(
      al_sym("data"),
      "rt_d_ef_len",
      "string",
      "len expects str, vec, map, slice, or list, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_at",
      "string",
      "at expects str, list, vec, typed vec, or slice, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_put",
      "string",
      "put expects vec, typed vec, f64-vec, or map, got "
    ),
    sexp(al_sym("data"), "rt_d_ef_int", "string", "int expects integer, str, or f64, got "),
    sexp(al_sym("data"), "rt_d_ef_sym", "string", "sym expects str, sym, or slice, got "),
    sexp(al_sym("data"), "rt_d_ef_vref", "string", "vec-ref expects vec, got "),
    sexp(al_sym("data"), "rt_d_ef_vset", "string", "vec-set expects vec, got "),
    sexp(al_sym("data"), "rt_d_ef_f64", "string", "expected an f64 value, got "),
    sexp(
      al_sym("data"),
      "rt_d_ef_f64v",
      "string",
      "f64-vec operation expects an f64-vec, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_f32v",
      "string",
      "f32-vec operation expects an f32-vec, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_i32v",
      "string",
      "i32-vec operation expects an i32-vec, got "
    ),
    sexp(al_sym("data"), "rt_d_ef_u8v", "string", "u8-vec operation expects a u8-vec, got "),
    sexp(
      al_sym("data"),
      "rt_d_ef_i64v",
      "string",
      "i64-vec operation expects an i64-vec, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_aplist",
      "string",
      "apply expects a proper list as its last argument, got "
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_vsz1",
      "string",
      "Vector size out of range (valid sizes are 0 to "
    ),
    sexp(al_sym("data"), "rt_d_ef_vsz2", "string", " elements)\n"),
    sexp(
      al_sym("data"),
      "rt_d_ef_vsz_33m",
      "string",
      "Vector size out of range (valid sizes are 0 to 33554432 elements)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_vsz_134m",
      "string",
      "Vector size out of range (valid sizes are 0 to 134217724 elements)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_ef_vsz_268m",
      "string",
      "Vector size out of range (valid sizes are 0 to 268435456 elements)\n"
    ),
    sexp(al_sym("data"), "rt_d_prof_hdr", "string", "PROFILE_TOP:\n"),
    sexp(al_sym("data"), "rt_d_prof_at", "string", "  at "),
    sexp(al_sym("data"), "rt_d_prof_calls", "string", " calls="),
    sexp(al_sym("data"), "rt_d_prof_cyc", "string", " cycles="),
    sexp(al_sym("data"), "rt_d_profj_hdr", "string", "{\"profile\":["),
    sexp(al_sym("data"), "rt_d_profj_fn", "string", "{\"fn\":\""),
    sexp(al_sym("data"), "rt_d_profj_calls", "string", "\",\"calls\":"),
    sexp(al_sym("data"), "rt_d_profj_cyc", "string", ",\"cycles\":"),
    sexp(al_sym("data"), "rt_d_profj_rbrace", "string", "}"),
    sexp(al_sym("data"), "rt_d_profj_comma", "string", ","),
    sexp(al_sym("data"), "rt_d_profj_end", "string", "]}\n"),
    sexp(al_sym("data"), "rt_d_profj_esc_q", "string", "\\\""),
    sexp(al_sym("data"), "rt_d_profj_esc_bs", "string", "\\\\"),
    sexp(al_sym("data"), "rt_d_profj_ufffd", "string", "\\ufffd"),
    sexp(al_sym("data"), "rt_d_env_profjson", "string", "ALIEN_PROFILE_JSON="),
    sexp(al_sym("data"), "rt_d_env_gcstats", "string", "ALIEN_GC_STATS="),
    sexp(al_sym("data"), "rt_d_env_noavx2", "string", "ALIEN_NO_AVX2=")
  );
}

/// Core I/O and error-trap routines rt_write_all through rt_fatal_str (part 1 of 4 of xa-air-rt-core-io-err-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_io_err_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_write_all",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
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
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
                sexp(al_sym("break")),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_write_cstr",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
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
          sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}))
        ),
        sexp(al_sym("call-void"), "rt_write_all", al_sym("fd"), al_sym("buf"), al_sym("slen"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_write_raw_cstr",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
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
        sexp(al_sym("call-void"), "rt_write_all", al_sym("fd"), al_sym("p"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_bt_scan_tbl",
      sexp(
        sexp(al_sym("ret_addr"), al_sym("i64")),
        sexp(al_sym("tbl"), al_sym("i64")),
        sexp(al_sym("end_addr"), al_sym("i64")),
        sexp(al_sym("best"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("ret_addr"), al_sym("end_addr"))
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("best_start"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("best"), int64_t{0})
          ),
          sexp(
            al_sym("best_name"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("best"), int64_t{8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("tbl"))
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
                al_sym("name"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(
                al_sym("clo"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("clo"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fn_start"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("clo")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u<"), al_sym("fn_start"), al_sym("ret_addr")),
                    sexp(al_sym("u>"), al_sym("fn_start"), al_sym("best_start"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("best_start"), al_sym("fn_start")),
                    sexp(al_sym("set!"), al_sym("best_name"), al_sym("name"))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bar_va"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("bar_va"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("bar_va"), al_sym("ret_addr")),
                    sexp(al_sym("u>"), al_sym("bar_va"), al_sym("best_start"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("best_start"), al_sym("bar_va")),
                    sexp(al_sym("set!"), al_sym("best_name"), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{0}, al_sym("best_start")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{8}, al_sym("best_name"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_bt_scan_tbl2",
      sexp(
        sexp(al_sym("ret_addr"), al_sym("i64")),
        sexp(al_sym("tbl"), al_sym("i64")),
        sexp(al_sym("end_addr"), al_sym("i64")),
        sexp(al_sym("best"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("ret_addr"), al_sym("end_addr"))
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("best_start"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("best"), int64_t{0})
          ),
          sexp(
            al_sym("best_name"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("best"), int64_t{8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("tbl"))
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
                al_sym("name"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(
                al_sym("fn_start"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("fn_start"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("fn_start"), al_sym("ret_addr")),
                sexp(al_sym("u>"), al_sym("fn_start"), al_sym("best_start"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("best_start"), al_sym("fn_start")),
                sexp(
                  al_sym("set!"),
                  al_sym("best_name"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("name"), int64_t{1}),
                    int64_t{0},
                    al_sym("name")
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{0}, al_sym("best_start")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{8}, al_sym("best_name"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_bt_scan_any",
      sexp(
        sexp(al_sym("ret_addr"), al_sym("i64")),
        sexp(al_sym("tbl"), al_sym("i64")),
        sexp(al_sym("end_addr"), al_sym("i64")),
        sexp(al_sym("best"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("ret_addr"), al_sym("end_addr"))
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("tbl"))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("magic"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("magic"), int64_t{1112817987}),
            sexp(
              al_sym("tailcall"),
              "rt_bt_scan_tbl2",
              al_sym("ret_addr"),
              sexp(al_sym("+"), al_sym("cur"), int64_t{24}),
              al_sym("end_addr"),
              al_sym("best")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("magic"), int64_t{1112817986}),
              sexp(
                al_sym("tailcall"),
                "rt_bt_scan_tbl",
                al_sym("ret_addr"),
                sexp(al_sym("+"), al_sym("cur"), int64_t{24}),
                al_sym("end_addr"),
                al_sym("best")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_bt_scan_tbl",
                al_sym("ret_addr"),
                al_sym("tbl"),
                al_sym("end_addr"),
                al_sym("best")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_print_backtrace",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("fp-get"))),
          sexp(al_sym("depth"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("printed"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("steps"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("aot_exp"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_exports_table")),
          sexp(al_sym("aot_end"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_init_program")),
          sexp(al_sym("best"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("fp"), int64_t{4096}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fp"), int64_t{7}), int64_t{0}),
            sexp(al_sym("<"), al_sym("depth"), int64_t{24}),
            sexp(al_sym("<"), al_sym("steps"), int64_t{4096})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ret_addr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{8})
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("best"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_bt_scan_any",
              al_sym("ret_addr"),
              al_sym("aot_exp"),
              al_sym("aot_end"),
              al_sym("best")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("jit_exp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("jit_end"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("jit_exp"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_bt_scan_any",
                    al_sym("ret_addr"),
                    al_sym("jit_exp"),
                    al_sym("jit_end"),
                    al_sym("best")
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("name"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("best"), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("name"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("printed"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("printed"), int64_t{1}),
                      sexp(
                        al_sym("call-void"),
                        "rt_write_cstr",
                        int64_t{2},
                        sexp(al_sym("data"), "rt_d_bt_hdr")
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_write_cstr",
                    int64_t{2},
                    sexp(al_sym("data"), "rt_d_bt_at")
                  ),
                  sexp(al_sym("call-void"), "rt_write_raw_cstr", int64_t{2}, al_sym("name")),
                  sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
                  sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("+"), al_sym("depth"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("prev_fp"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<="), al_sym("prev_fp"), al_sym("fp")),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("-"), al_sym("prev_fp"), al_sym("fp")),
                    int64_t{16777216}
                  ),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("prev_fp"), int64_t{7}), int64_t{0})
                ),
                sexp(al_sym("break"))
              ),
              sexp(al_sym("set!"), al_sym("fp"), al_sym("prev_fp")),
              sexp(al_sym("set!"), al_sym("steps"), sexp(al_sym("+"), al_sym("steps"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("printed"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fatal_nl",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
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
                  sexp(al_sym("i64->ptr"), al_sym("obj")),
                  sexp(al_sym("+"), int64_t{15}, al_sym("n"))
                )
              ),
              int64_t{10}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl"))
      )
    )
  );
}

/// Core I/O and error-trap routines rt_restore_heap_regs and rt_fatal_str (part 1b of xa-air-rt-core-io-err-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_io_err_part_1b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_restore_heap_regs",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("aarch64"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("sb_fp"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{344})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ct"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{208})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ct_fp"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("ct"), int64_t{4096}),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ct"), int64_t{7}), int64_t{0})
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ct")), int64_t{8}),
                  int64_t{0}
                )
              ),
              sexp(al_sym("cur_fp"), al_sym("i64"), sexp(al_sym("fp-get"))),
              sexp(al_sym("child_fp"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("stop0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("sb_fp"), al_sym("cur_fp")),
                  al_sym("sb_fp"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("stop_fp"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>"), al_sym("ct_fp"), al_sym("cur_fp")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("stop0"), int64_t{0}),
                      sexp(al_sym("u<"), al_sym("ct_fp"), al_sym("stop0"))
                    )
                  ),
                  al_sym("ct_fp"),
                  al_sym("stop0")
                )
              ),
              sexp(al_sym("steps"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("cur_fp"), int64_t{4096}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur_fp"), int64_t{7}), int64_t{0}),
                sexp(al_sym("<"), al_sym("steps"), int64_t{65536}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("stop_fp"), int64_t{0}),
                  sexp(al_sym("u<"), al_sym("cur_fp"), al_sym("stop_fp"))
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
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{5921370}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("q12"),
                        al_sym("i64"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{4}), int64_t{15})
                      ),
                      sexp(al_sym("q13"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{15})),
                      sexp(
                        al_sym("q12_ok"),
                        al_sym("b1"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("q12"), int64_t{0}),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("q12"), int64_t{2}),
                            sexp(al_sym("<="), al_sym("q12"), int64_t{6})
                          )
                        )
                      ),
                      sexp(
                        al_sym("q13_ok"),
                        al_sym("b1"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("q13"), int64_t{0}),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("q13"), int64_t{2}),
                            sexp(al_sym("<="), al_sym("q13"), int64_t{6})
                          )
                        )
                      ),
                      sexp(
                        al_sym("max_q"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("q12"), al_sym("q13")),
                          al_sym("q12"),
                          al_sym("q13")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        al_sym("q12_ok"),
                        al_sym("q13_ok"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("q12"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("q13"), int64_t{0})
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("q12"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("q12"), al_sym("q13"))
                        ),
                        sexp(al_sym("!="), al_sym("child_fp"), int64_t{0}),
                        sexp(
                          al_sym("u>="),
                          sexp(al_sym("-"), al_sym("cur_fp"), al_sym("child_fp")),
                          sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("max_q"), int64_t{3}), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur_fp"), int64_t{8})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("q12"), int64_t{0}),
                          sexp(
                            al_sym("hp-set"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), al_sym("cur_fp"), sexp(al_sym("shl"), al_sym("q12"), int64_t{3}))
                              ),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("q13"), int64_t{0}),
                          sexp(
                            al_sym("hl-set"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), al_sym("cur_fp"), sexp(al_sym("shl"), al_sym("q13"), int64_t{3}))
                              ),
                              int64_t{0}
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
                  sexp(
                    al_sym("prev_fp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_fp")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<="), al_sym("prev_fp"), al_sym("cur_fp")),
                    sexp(
                      al_sym("u>"),
                      sexp(al_sym("-"), al_sym("prev_fp"), al_sym("cur_fp")),
                      int64_t{16777216}
                    ),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("prev_fp"), int64_t{7}), int64_t{0})
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(al_sym("set!"), al_sym("child_fp"), al_sym("cur_fp")),
                sexp(al_sym("set!"), al_sym("cur_fp"), al_sym("prev_fp")),
                sexp(al_sym("set!"), al_sym("steps"), sexp(al_sym("+"), al_sym("steps"), int64_t{1}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fatal_str",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_err_pfx")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
      sexp(al_sym("call-void"), "rt_fatal_nl", al_sym("msg")),
      sexp(al_sym("call-void"), "rt_print_backtrace"),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_fatal_str_plain",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_err_pfx")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
      sexp(al_sym("call-void"), "rt_fatal_nl", al_sym("msg")),
      sexp(al_sym("call-void"), "rt_print_backtrace"),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_freeze_noop",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_cli_noop_id",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_apply_list_zero",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("args"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("args")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_arity"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("tailcall"), "rt_call_clo", al_sym("clo"), int64_t{0}, int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_t_only",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sym_t_obj"))
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{8216}),
        sexp(
          al_sym("store"),
          al_sym("val"),
          al_sym("p"),
          int64_t{8},
          sexp(al_sym("data"), "rt_d_t")
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("p")), int64_t{3})
          )
        )
      )
    )
  );
}

/// Core I/O and error-trap routines rt_type_name through rt_err_i64raw_ovf (part 2 of 4 of xa-air-rt-core-io-err-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_io_err_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_type_name",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("word"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tag"), al_sym("i64"), sexp(al_sym("and"), al_sym("word"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tag"), int64_t{6})
          ),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_int"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{1}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_pair"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{2}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_str"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{3}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_sym"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{4}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_fn"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{5}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("word"), int64_t{4096}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_obj")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("kind"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("word"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{104}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_vec"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{88}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_f32v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{136}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_i64v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{168}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_map"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{184}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_i32v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{200}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_slice"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{208}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_strbuf"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{64}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_eb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{96}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_mb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{216}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_f64"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{248}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_u8v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{56}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_f64v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("kind"), int64_t{72}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_pid"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("kind"), int64_t{120}),
                  sexp(al_sym("=="), al_sym("kind"), int64_t{152})
                ),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_struct"))
              ),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_obj"))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_nil"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_pair",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_pair"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_pair_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_pair"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_num",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_not_num"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_str",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_not_str"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_vec",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_not_vec"))
    ),
    sexp(
      al_sym("routine"),
      "rt_div_zero",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_div_zero"))
    ),
    sexp(
      al_sym("routine"),
      "rt_prim_oob",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_oob"))
    ),
    sexp(
      al_sym("routine"),
      "rt_prim_oob_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_prim_oob"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_str_big",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_str_big"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_str_big_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_str_big"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_arity",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_arity"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_notfn",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_notfn"))
    ),
    sexp(
      al_sym("routine"),
      "rt_gc_oom",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_gc_oom"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sb_stack_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_stk_ovf"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_user",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_user"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_type",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_type"))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_type_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_type"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_str_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_not_num_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_err_i64raw_ovf",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_i64raw_ovf"))
    )
  );
}

/// Core I/O and error-trap routines rt_err_i64_msg through rt_clo_name (part 3 of 4 of xa-air-rt-core-io-err-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_io_err_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_err_i64_msg",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ovf"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_int"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_pair"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_str"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_sym"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_fn"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("w"), int64_t{4096}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_obj")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sub"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_vec"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_f32v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_i64v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_map"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_i32v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_slice"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_type_mb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_f64"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_u8v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_f64v"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_pid"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{152})
                ),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_struct"))
              ),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_obj"))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_nil"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_i64_val",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_fatal_str",
        sexp(al_sym("call"), "rt_err_i64_msg", al_sym("w"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_sb_cap_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_sb_cap"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sandbox_fuel_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_fuel"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sb_charge",
      sexp(sexp(al_sym("cost"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0}
            ),
            int64_t{2}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("cost")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
              int64_t{0},
              sexp(al_sym("-"), al_sym("cur"), al_sym("cost"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_catch_depth",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_catch_depth"))
    ),
    sexp(
      al_sym("routine"),
      "rt_rem_slot",
      sexp(sexp(al_sym("slot_addr"), al_sym("i64")), sexp(al_sym("vw"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_arena_unwind_to",
      sexp(sexp(al_sym("fp"), al_sym("i64")), sexp(al_sym("cb"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_val_to_raw_i64",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_val_to_i64", al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_i64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("sar"), al_sym("s"), int64_t{3}), al_sym("x")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_i64raw_ovf"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_expects",
      sexp(sexp(al_sym("pfx"), al_sym("val")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pfx")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{2}),
            sexp(al_sym("u<"), al_sym("pw"), int64_t{4096})
          ),
          sexp(al_sym("tailcall"), "rt_err_type")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pw"), int64_t{2})),
                int64_t{0}
              )
            ),
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pw"), int64_t{6})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{255}), int64_t{16}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("totb"), int64_t{7}), int64_t{0}),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{256}),
              sexp(al_sym("u<"), al_sym("totb"), sexp(al_sym("+"), al_sym("slen"), int64_t{16}))
            ),
            sexp(al_sym("tailcall"), "rt_err_type")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ty"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_type_name", sexp(al_sym("i64->val"), al_sym("w")))
              ),
              sexp(
                al_sym("m1"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_append2", al_sym("pfx"), al_sym("ty"))
              ),
              sexp(
                al_sym("m2"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_append2", al_sym("m1"), sexp(al_sym("data"), "rt_d_nl"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("m2"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_clo_name_in_table",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("tbl"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("tbl"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                int64_t{4}
              ),
              al_sym("w")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_clo_name",
      sexp(sexp(al_sym("clo"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo"))),
          sexp(
            al_sym("name"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_clo_name_in_table",
              al_sym("w"),
              sexp(al_sym("sym-addr"), "xa_exports_table")
            )
          ),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("name"), int64_t{0}),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("name"),
              sexp(
                al_sym("call"),
                "rt_clo_name_in_table",
                al_sym("w"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
                  int64_t{0}
                )
              )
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("name"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("node"), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("name"),
                  sexp(
                    al_sym("call"),
                    "rt_clo_name_in_table",
                    al_sym("w"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554376})),
                      int64_t{0}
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
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("nm"), al_sym("val"), sexp(al_sym("data"), "rt_d_type_fn"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("name"), int64_t{0}),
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
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("name")),
                      al_sym("n")
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("nm"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("i64->ptr"), al_sym("name")),
                    al_sym("n")
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("nm"))
        )
      )
    )
  );
}

/// Core I/O and error-trap routines rt_core_fmt_u64 through rt_err_len_type (part 4 of 4 of xa-air-rt-core-io-err-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_io_err_part_4() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_core_fmt_u64",
      sexp(sexp(al_sym("u"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("buf_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{24}),
          sexp(al_sym("v"), al_sym("i64"), al_sym("u"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("v"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("i"), int64_t{23}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("buf_i")),
              int64_t{23},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{48})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("v"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("v"), int64_t{10})),
                sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("urem"), al_sym("v"), int64_t{10}))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("buf_i")),
                al_sym("i"),
                sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), int64_t{48}, al_sym("r")))
              ),
              sexp(al_sym("set!"), al_sym("v"), al_sym("q"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), int64_t{24}, al_sym("i"))),
            sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n")))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf_i"), al_sym("i"))),
            al_sym("n")
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_arity_clo",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("got"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{4}),
            sexp(al_sym("u<"), al_sym("w"), int64_t{4096}),
            sexp(al_sym("u>"), al_sym("got"), int64_t{1030})
          ),
          sexp(al_sym("tailcall"), "rt_err_arity")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{4})),
                int64_t{0}
              )
            ),
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
            sexp(
              al_sym("ar"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), int64_t{12})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("nenv"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), int64_t{20})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{255}), int64_t{32}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("totb"), int64_t{7}), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ar"), int64_t{1030}),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                    sexp(al_sym("=="), al_sym("nenv"), int64_t{0})
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("totb"), int64_t{40}),
                    sexp(al_sym("u<="), al_sym("nenv"), int64_t{67108864}),
                    sexp(
                      al_sym("=="),
                      al_sym("totb"),
                      sexp(al_sym("+"), int64_t{40}, sexp(al_sym("shl"), al_sym("nenv"), int64_t{3}))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_err_arity")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nm"), al_sym("val"), sexp(al_sym("call"), "rt_clo_name", al_sym("clo")))),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("m1"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    sexp(al_sym("data"), "rt_d_ar_pfx"),
                    al_sym("nm")
                  )
                ),
                sexp(
                  al_sym("m2"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m1"),
                    sexp(al_sym("data"), "rt_d_ar_expects")
                  )
                ),
                sexp(
                  al_sym("m3"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m2"),
                    sexp(al_sym("call"), "rt_core_fmt_u64", al_sym("ar"))
                  )
                ),
                sexp(
                  al_sym("m4"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m3"),
                    sexp(al_sym("data"), "rt_d_ar_arg")
                  )
                ),
                sexp(
                  al_sym("m5"),
                  al_sym("val"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ar"), int64_t{1}),
                    al_sym("m4"),
                    sexp(al_sym("call"), "rt_str_append2", al_sym("m4"), sexp(al_sym("data"), "rt_d_ar_s"))
                  )
                ),
                sexp(
                  al_sym("m6"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m5"),
                    sexp(al_sym("data"), "rt_d_ar_got")
                  )
                ),
                sexp(
                  al_sym("m7"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_str_append2",
                    al_sym("m6"),
                    sexp(al_sym("call"), "rt_core_fmt_u64", al_sym("got"))
                  )
                ),
                sexp(
                  al_sym("m8"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_append2", al_sym("m7"), sexp(al_sym("data"), "rt_d_nl"))
                )
              ),
              sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("m8"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_len_type",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noreturn")),
      sexp(
        al_sym("tailcall"),
        "rt_err_expects",
        sexp(al_sym("data"), "rt_d_ef_len"),
        sexp(al_sym("val->i64"), al_sym("x"))
      )
    )
  );
}

/// Returns M4a core low-level write helpers, fatal/type/arity/OOB error traps, and stub GC/arena/i64 helpers.
[[nodiscard]] AlVal xa_air_rt_core_io_err_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_io_err_part_4();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_io_err_part_3(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_io_err_part_2(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_core_io_err_part_1b(), _x_th_3);
  return xa_append_fast(xa_air_rt_core_io_err_part_1(), _x_th_4);
}

/// Core allocator and copying-GC routines rt_alloc through rt_gc_sweep_syms (part 1 of 2 of xa-air-rt-core-gc-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_gc_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_alloc",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("nbytes"), int64_t{1}), int64_t{536870911}),
        sexp(al_sym("tailcall"), "rt_alloc_slow", al_sym("nbytes"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("sz")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(al_sym("ret"), al_sym("cur"))
          ),
          sexp(al_sym("tailcall"), "rt_alloc_slow", al_sym("sz"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_alloc_slow",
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
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("sz")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("not"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("np"), al_sym("p")),
              sexp(al_sym("u<="), al_sym("np"), sexp(al_sym("hl-get")))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_entry"),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("hp-get"))),
            sexp(al_sym("set!"), al_sym("np"), sexp(al_sym("+"), al_sym("p"), al_sym("sz"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("np"), al_sym("p")),
                  sexp(al_sym("u<="), al_sym("np"), sexp(al_sym("hl-get")))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_gc_grow_for", al_sym("sz")),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("hp-get"))),
                sexp(al_sym("set!"), al_sym("np"), sexp(al_sym("+"), al_sym("p"), al_sym("sz"))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("not"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>="), al_sym("np"), al_sym("p")),
                      sexp(al_sym("u<="), al_sym("np"), sexp(al_sym("hl-get")))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_gc_oom"),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("hp-set"), al_sym("np")),
        sexp(al_sym("ret"), al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_gc_copy",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("from_s"), al_sym("i64")),
        sexp(al_sym("from_e"), al_sym("i64")),
        sexp(al_sym("to_ptr_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
          al_sym("let"),
          sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{-8}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("obj"), al_sym("from_s")),
              sexp(al_sym("u>="), al_sym("obj"), al_sym("from_e"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          ),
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
                sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("to_ptr_slot"))),
                sexp(
                  al_sym("dst"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0})
                ),
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("tp"),
                int64_t{0},
                sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{8},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                  )
                ),
                sexp(al_sym("memcpy"), al_sym("dp"), al_sym("op"), al_sym("totb"))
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
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_gc_scan_range",
      sexp(
        sexp(al_sym("start_i"), al_sym("i64")),
        sexp(al_sym("end_i"), al_sym("i64")),
        sexp(al_sym("from_s"), al_sym("i64")),
        sexp(al_sym("from_e"), al_sym("i64")),
        sexp(al_sym("to_ptr_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("start_i"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("cur"), al_sym("end_i")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old_v"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("old_v"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), al_sym("old_v"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("new_v"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_gc_copy",
                      al_sym("old_v"),
                      al_sym("from_s"),
                      al_sym("from_e"),
                      al_sym("to_ptr_slot")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("new_v"), al_sym("old_v")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{0},
                    al_sym("new_v")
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
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("a"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), al_sym("a"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("na"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_gc_copy",
                      al_sym("a"),
                      al_sym("from_s"),
                      al_sym("from_e"),
                      al_sym("to_ptr_slot")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("na"), al_sym("a")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("na"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("b"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), al_sym("b"), int64_t{7})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_gc_copy",
                      al_sym("b"),
                      al_sym("from_s"),
                      al_sym("from_e"),
                      al_sym("to_ptr_slot")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nb"), al_sym("b")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nb"))
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), int64_t{24}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("next"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("totb")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{16}),
            sexp(al_sym("ret"), al_sym("next"))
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
                "rt_gc_scan_range",
                sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                sexp(
                  al_sym("+"),
                  al_sym("p"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                ),
                al_sym("from_s"),
                al_sym("from_e"),
                al_sym("to_ptr_slot")
              ),
              sexp(al_sym("ret"), al_sym("next"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_gc_scan_range",
                sexp(al_sym("+"), al_sym("p"), int64_t{32}),
                al_sym("next"),
                al_sym("from_s"),
                al_sym("from_e"),
                al_sym("to_ptr_slot")
              ),
              sexp(al_sym("ret"), al_sym("next"))
            )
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
              "rt_gc_scan_range",
              sexp(al_sym("+"), al_sym("p"), int64_t{8}),
              sexp(al_sym("+"), al_sym("p"), int64_t{16}),
              al_sym("from_s"),
              al_sym("from_e"),
              al_sym("to_ptr_slot")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(
                al_sym("call-void"),
                "rt_gc_scan_range",
                sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                sexp(al_sym("+"), al_sym("p"), int64_t{24}),
                al_sym("from_s"),
                al_sym("from_e"),
                al_sym("to_ptr_slot")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                sexp(
                  al_sym("call-void"),
                  "rt_gc_scan_range",
                  sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                  al_sym("next"),
                  al_sym("from_s"),
                  al_sym("from_e"),
                  al_sym("to_ptr_slot")
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("next"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_gc_sweep_syms",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("from_s"), al_sym("i64")),
        sexp(al_sym("from_e"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("prev_addr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{104})),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head")))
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
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("cur"), al_sym("from_s")),
                sexp(al_sym("u<"), al_sym("cur"), al_sym("from_e"))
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
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev_addr")),
                    int64_t{0},
                    al_sym("nxt")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("prev_addr"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      )
    )
  );
}

/// Core allocator and copying-GC routines rt_gc_run through rt_gc_grow_for (part 2 of 2 of xa-air-rt-core-gc-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_gc_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_gc_run",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("from_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("from_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("sz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sz0"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("from_e"), al_sym("from_s")),
                sexp(al_sym("-"), al_sym("from_e"), al_sym("from_s")),
                int64_t{65536}
              ),
              al_sym("sz0")
            )
          ),
          sexp(al_sym("to_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
          sexp(al_sym("to_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("to_s"), int64_t{0}),
            sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s")), al_sym("sz"))
          ),
          sexp(
            al_sym("progn"),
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
                    al_sym("sz"),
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
              sexp(al_sym("set!"), al_sym("to_s"), al_sym("m")),
              sexp(al_sym("set!"), al_sym("to_e"), sexp(al_sym("+"), al_sym("m"), al_sym("sz")))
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
            al_sym("if"),
            sexp(al_sym("!="), al_sym("from_s"), int64_t{0}),
            sexp(
              al_sym("progn"),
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
                          "rt_gc_scan_range",
                          al_sym("s_beg"),
                          al_sym("s_end"),
                          al_sym("from_s"),
                          al_sym("from_e"),
                          al_sym("to_slot")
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
                              "rt_gc_scan_range",
                              al_sym("s_beg"),
                              al_sym("s_end"),
                              al_sym("from_s"),
                              al_sym("from_e"),
                              al_sym("to_slot")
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
                "rt_gc_scan_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
                sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
                al_sym("from_s"),
                al_sym("from_e"),
                al_sym("to_slot")
              ),
              sexp(
                al_sym("call-void"),
                "rt_gc_scan_range",
                sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
                sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
                al_sym("from_s"),
                al_sym("from_e"),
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
                    "rt_gc_scan_range",
                    al_sym("jrs"),
                    al_sym("jre"),
                    al_sym("from_s"),
                    al_sym("from_e"),
                    al_sym("to_slot")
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
                    "rt_gc_scan_range",
                    sexp(al_sym("+"), al_sym("tc"), int64_t{512}),
                    sexp(
                      al_sym("+"),
                      al_sym("tc"),
                      sexp(al_sym("+"), int64_t{512}, sexp(al_sym("*"), al_sym("eargc"), int64_t{8}))
                    ),
                    al_sym("from_s"),
                    al_sym("from_e"),
                    al_sym("to_slot")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("scan"), al_sym("i64"), al_sym("to_s"))),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("u<"),
                    al_sym("scan"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("scan"),
                    sexp(
                      al_sym("call"),
                      "rt_gc_scan_obj",
                      al_sym("scan"),
                      al_sym("from_s"),
                      al_sym("from_e"),
                      al_sym("to_slot")
                    )
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_gc_sweep_syms",
                al_sym("tc"),
                al_sym("from_s"),
                al_sym("from_e")
              )
            )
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
            sexp(al_sym("tc-store"), al_sym("old-alt-start"), al_sym("from_s")),
            sexp(al_sym("tc-store"), al_sym("old-alt-end"), al_sym("from_e")),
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
            sexp(al_sym("hl-set"), al_sym("to_e"))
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
          al_sym("let"),
          sexp(
            sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
            sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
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
              sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("m"), al_sym("new_sz")))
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

/// Returns M4a core noguard copying-GC routines (rt_alloc, rt_alloc_slow, copy, scan, sweep, run, grow_for).
[[nodiscard]] AlVal xa_air_rt_core_gc_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_gc_part_2();
  return xa_append_fast(xa_air_rt_core_gc_part_1(), _x_th_1);
}

/// Core number and predicate routines rt_add2 through rt_b_fx_ge (part 1 of 3 of xa-air-rt-core-num-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_num_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_add2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_sub2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mul2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(al_sym("*"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3}), al_sym("wb"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_div2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wb"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_div_zero"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ax"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
            sexp(al_sym("bx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("sdiv"), al_sym("ax"), al_sym("bx"))),
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("srem"), al_sym("ax"), al_sym("bx")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("r"), al_sym("bx")), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("-"), al_sym("q"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("q"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mod2",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wb"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_div_zero"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ax"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
            sexp(al_sym("bx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("srem"), al_sym("ax"), al_sym("bx")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(al_sym("<"), sexp(al_sym("xor"), al_sym("r"), al_sym("bx")), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), al_sym("bx")))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("r"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_lt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_gt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_le",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_ge",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_num_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_add",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_add2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_sub",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_sub2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_mul",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_mul2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_div",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_div2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_mod",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_mod2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_lt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_lt", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_gt",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_gt", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_le",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_le", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fx_ge",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_ge", al_sym("a"), al_sym("b"))
    )
  );
}

/// Core number and predicate routines rt_b_fx_eq through rt_b_add (part 2 of 3 of xa-air-rt-core-num-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_num_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_fx_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_b_num_eq", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxand",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("and"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxor",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxxor",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("xor"), al_sym("wa"), al_sym("wb")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxshl",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(al_sym("shl"), al_sym("wa"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxshr",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("sar"),
                sexp(al_sym("sar"), al_sym("wa"), int64_t{3}),
                sexp(al_sym("sar"), al_sym("wb"), int64_t{3})
              ),
              int64_t{3}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_fxmulhi",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_err_not_num_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("and"),
              sexp(al_sym("shl"), sexp(al_sym("mulh"), al_sym("wa"), al_sym("wb")), int64_t{1}),
              int64_t{-8}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_numberp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tg"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
              sexp(al_sym("=="), al_sym("tg"), int64_t{6})
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_null",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), sexp(al_sym("entry"), "rt_b_not")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_pairp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_symbolp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
            int64_t{3}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_stringp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
            int64_t{2}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_functionp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
            int64_t{4}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_vecp",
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("a")),
            sexp(al_sym("val->i64"), al_sym("b"))
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_variadic_arg",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("args")), int64_t{7}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("loadx"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("argv")),
            al_sym("i"),
            int64_t{8},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("loadx"),
          al_sym("val"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("args")), int64_t{5})
          ),
          al_sym("i"),
          int64_t{8},
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_variadic_f64p",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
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
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_add",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    al_sym("argv"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_variadic_add",
                sexp(nullptr),
                al_sym("argc"),
                sexp(al_sym("ptr->i64"), al_sym("argv"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("+"), al_sym("acc"), al_sym("w")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("xor"), al_sym("s"), al_sym("acc")),
                    sexp(al_sym("xor"), al_sym("s"), al_sym("w"))
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_variadic_add",
                  sexp(nullptr),
                  al_sym("argc"),
                  sexp(al_sym("ptr->i64"), al_sym("argv"))
                )
              ),
              sexp(al_sym("set!"), al_sym("acc"), al_sym("s")),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("acc")))
      )
    )
  );
}

/// Core number and predicate routines rt_variadic_add through rt_mul2_fold (part 3 of 3 of xa-air-rt-core-num-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_num_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_variadic_add",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), al_sym("argv")),
          sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{0})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("argc"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), int64_t{0})
              ),
              sexp(
                al_sym("a1"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a0")), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a1")), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("facc"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_add2", al_sym("a0"), al_sym("a1"))
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{2})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("fe"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("j"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("fe")), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_err_expects",
                          sexp(al_sym("data"), "rt_d_ef_f64"),
                          sexp(al_sym("val->i64"), al_sym("fe"))
                        ),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("facc"),
                      sexp(al_sym("call"), "rt_add2", al_sym("facc"), al_sym("fe"))
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                ),
                sexp(al_sym("ret"), al_sym("facc"))
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("elem"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("i"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_add2", al_sym("acc"), al_sym("elem"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_mul",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_variadic_mul",
        sexp(nullptr),
        al_sym("argc"),
        sexp(al_sym("ptr->i64"), al_sym("argv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_variadic_mul",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), al_sym("argv")),
          sexp(al_sym("acc"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{8})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("argc"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), int64_t{0})
              ),
              sexp(
                al_sym("a1"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a0")), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a1")), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("facc"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_mul2", al_sym("a0"), al_sym("a1"))
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{2})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("fe"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("j"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("fe")), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_err_expects",
                          sexp(al_sym("data"), "rt_d_ef_f64"),
                          sexp(al_sym("val->i64"), al_sym("fe"))
                        ),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("facc"),
                      sexp(al_sym("call"), "rt_mul2", al_sym("facc"), al_sym("fe"))
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                ),
                sexp(al_sym("ret"), al_sym("facc"))
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("elem"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("i"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_mul2", al_sym("acc"), al_sym("elem"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sub",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("argc"), int64_t{1}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_arity"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(
            al_sym("first"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("av")),
              int64_t{0},
              int64_t{8},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
          sexp(
            al_sym("tailcall"),
            "rt_sub2",
            sexp(al_sym("i64->val"), int64_t{0}),
            al_sym("first")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("val"), al_sym("first")),
            sexp(al_sym("f64_fold"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("argc"), int64_t{3}),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_variadic_f64p", al_sym("first")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("f64_fold"),
              sexp(
                al_sym("call"),
                "rt_variadic_f64p",
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  int64_t{1},
                  int64_t{8},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("elem"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("av")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("f64_fold"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("elem")), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_err_expects",
                    sexp(al_sym("data"), "rt_d_ef_f64"),
                    sexp(al_sym("val->i64"), al_sym("elem"))
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_sub2", al_sym("acc"), al_sym("elem"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_add2_fold",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a")), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("b")), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_err_expects",
            sexp(al_sym("data"), "rt_d_ef_f64"),
            sexp(al_sym("val->i64"), al_sym("b"))
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("tailcall"), "rt_add2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sub2_fold",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a")), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("b")), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_err_expects",
            sexp(al_sym("data"), "rt_d_ef_f64"),
            sexp(al_sym("val->i64"), al_sym("b"))
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("tailcall"), "rt_sub2", al_sym("a"), al_sym("b"))
    ),
    sexp(
      al_sym("routine"),
      "rt_mul2_fold",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("a")), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_variadic_f64p", al_sym("b")), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_err_expects",
            sexp(al_sym("data"), "rt_d_ef_f64"),
            sexp(al_sym("val->i64"), al_sym("b"))
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("tailcall"), "rt_mul2", al_sym("a"), al_sym("b"))
    )
  );
}

/// Core 64-bit bit-manipulation routines (`i64-popcnt`, `i64-ctz`, `i64-clz`, plus `rt_b_i64_bit_raw`).
// local
[[nodiscard]] AlVal xa_air_rt_core_bitop_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_i64_bit_raw",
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
          sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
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
            sexp(al_sym(">"), al_sym("nl"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_i64raw_ovf"),
              sexp(al_sym("ret"), int64_t{0})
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
              ),
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(al_sym("or"), al_sym("lo"), sexp(al_sym("shl"), al_sym("hi"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("sign"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("u"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("u"), int64_t{-9223372036854775807LL-1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_i64raw_ovf"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), int64_t{0}, al_sym("u")))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_popcnt",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("popcnt"), sexp(al_sym("sar"), al_sym("w"), int64_t{3})),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("call"), "rt_b_i64_bit_raw", al_sym("x")))),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("popcnt"), al_sym("u")), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_ctz",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("ctz"), sexp(al_sym("sar"), al_sym("w"), int64_t{3})),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("call"), "rt_b_i64_bit_raw", al_sym("x")))),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("ctz"), al_sym("u")), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_clz",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("clz"), sexp(al_sym("sar"), al_sym("w"), int64_t{3})),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("call"), "rt_b_i64_bit_raw", al_sym("x")))),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("clz"), al_sym("u")), int64_t{3})
            )
          )
        )
      )
    )
  );
}

/// Returns M4a core fixnum/variadic arithmetic, bitwise fx* ops, 64-bit bitops, comparisons, eq, and type predicates.
[[nodiscard]] AlVal xa_air_rt_core_num_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_bitop_routines();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_num_part_3(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_num_part_2(), _x_th_2);
  return xa_append_fast(xa_air_rt_core_num_part_1(), _x_th_3);
}

/// Core pair and list routines rt_cons_slow through rt_b_elt (part 1 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_cons_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("a")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("b")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_cons",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("a")),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("b")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_cons_slow", al_sym("a"), al_sym("b"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_car",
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
          sexp(al_sym("tailcall"), "rt_err_pair_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
            int64_t{8}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_cdr",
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
          sexp(al_sym("tailcall"), "rt_err_pair_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
            int64_t{16}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_length",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                  int64_t{8}
                ),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                )
              ),
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    ),
                    int64_t{3}
                  )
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
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_length_slow", al_sym("v"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), al_sym("w")),
            sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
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
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_length_slow",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cnt"), int64_t{63}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1})
          ),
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
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_nth",
      sexp(sexp(al_sym("idx"), al_sym("val")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_nth_slow", al_sym("idx"), al_sym("lst"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("i"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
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
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_nth_slow",
      sexp(sexp(al_sym("idx"), al_sym("val")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))),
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
          al_sym("let"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{63}), int64_t{0}),
                sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1})
              ),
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
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1})
              ),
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
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{8}
              )
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_elt",
      sexp(sexp(al_sym("col"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("idx")), int64_t{7}),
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
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_b_string_ref", al_sym("col"), al_sym("idx"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{104}),
              sexp(al_sym("tailcall"), "rt_b_vec_ref", al_sym("col"), al_sym("idx"))
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_nth", al_sym("idx"), al_sym("col"))
      )
    )
  );
}

/// Core pair and list routines rt_reverse_slow through rt_b_append (part 2 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_reverse_slow",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_reverse_onto",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("acc"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("out"), al_sym("val"), al_sym("acc")),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("progn"),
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
                  sexp(
                    al_sym("cp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("hd"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("tl"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
                  ),
                  sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{24}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("hp-set"), al_sym("nxt")),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
                      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("hd")),
                      sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("out"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("out"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("out"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("out"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        ),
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
              al_sym("out"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), al_sym("out"))
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_reverse",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur0"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur0"), int64_t{24}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt0"), sexp(al_sym("hl-get"))),
            sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
          ),
          sexp(al_sym("hp-set"), al_sym("nxt0")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur0")),
            int64_t{0},
            int64_t{6152}
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("cur0")),
            int64_t{8},
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur0")),
            int64_t{16},
            int64_t{7}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("c"),
          sexp(
            al_sym("val->i64"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("tailcall"),
                "rt_reverse_onto",
                sexp(al_sym("i64->val"), al_sym("c")),
                sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("cur"), int64_t{23}))
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{0},
              int64_t{6152}
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8},
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{16},
              sexp(al_sym("-"), al_sym("cur"), int64_t{23})
            ),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("-"), sexp(al_sym("hp-get")), int64_t{23}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_list",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{33554432}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("*"), al_sym("argc"), int64_t{24})),
            sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), al_sym("totb")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("progn"),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("wp"), al_sym("i64"), al_sym("hp0")),
                  sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
                  sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("argc"), int64_t{1})),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("last")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("nwp"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), int64_t{24}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wp")),
                      int64_t{0},
                      int64_t{6152}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("wp")),
                      int64_t{8},
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("av")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wp")),
                      int64_t{16},
                      sexp(al_sym("or"), al_sym("nwp"), int64_t{1})
                    ),
                    sexp(al_sym("set!"), al_sym("wp"), al_sym("nwp")),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wp")),
                  int64_t{0},
                  int64_t{6152}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("wp")),
                  int64_t{8},
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("av")),
                    al_sym("last"),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wp")),
                  int64_t{16},
                  int64_t{7}
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{1}))
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_variadic_list",
        sexp(nullptr),
        al_sym("argc"),
        sexp(al_sym("ptr->i64"), al_sym("argv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_variadic_list",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), al_sym("argv")),
          sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("argc"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("elem"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("i"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("elem"), al_sym("acc"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_append",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_variadic_append",
        sexp(nullptr),
        al_sym("argc"),
        sexp(al_sym("ptr->i64"), al_sym("argv"))
      )
    )
  );
}

/// Core pair and list routines rt_variadic_append through rt_core_nan_cand (part 3 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_3() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_variadic_append",
      sexp(
        sexp(al_sym("args"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("argv"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), al_sym("argv")),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("argc"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("args")), int64_t{7}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i0"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("i0"), al_sym("lim")),
                sexp(al_sym("<="), al_sym("n"), int64_t{33554432})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("av")),
                        al_sym("i0"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c0"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("<="), al_sym("n"), int64_t{33554432})
                  ),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
                  sexp(
                    al_sym("set!"),
                    al_sym("c0"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c0"), int64_t{1})),
                        int64_t{16}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i0"), sexp(al_sym("+"), al_sym("i0"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  al_sym("lim"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("n"), int64_t{33554432}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("*"), al_sym("n"), int64_t{24})),
                  sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("hlim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
                    sexp(al_sym("u<="), al_sym("nxt"), al_sym("hlim"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("hp-set"), al_sym("nxt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("wp"), al_sym("i64"), al_sym("hp0")),
                        sexp(al_sym("i1"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("i1"), al_sym("lim")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("c1"),
                              al_sym("i64"),
                              sexp(
                                al_sym("val->i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("val"),
                                  sexp(al_sym("i64->ptr"), al_sym("av")),
                                  al_sym("i1"),
                                  int64_t{8},
                                  int64_t{0}
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c1"), int64_t{7}), int64_t{1}),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("cp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c1"), int64_t{1}))
                                ),
                                sexp(
                                  al_sym("hd"),
                                  al_sym("val"),
                                  sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
                                ),
                                sexp(
                                  al_sym("tl"),
                                  al_sym("i64"),
                                  sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16}))
                                ),
                                sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wp"))),
                                sexp(al_sym("nwp"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), int64_t{24}))
                              ),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, int64_t{6152}),
                              sexp(al_sym("store"), al_sym("val"), al_sym("wpp"), int64_t{8}, al_sym("hd")),
                              sexp(
                                al_sym("store"),
                                al_sym("val"),
                                al_sym("wpp"),
                                int64_t{16},
                                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("nwp"), int64_t{1}))
                              ),
                              sexp(al_sym("set!"), al_sym("wp"), al_sym("nwp")),
                              sexp(al_sym("set!"), al_sym("c1"), al_sym("tl"))
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("i1"), sexp(al_sym("+"), al_sym("i1"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{24})),
                        int64_t{16},
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("av")),
                          al_sym("lim"),
                          int64_t{8},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{1}))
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
            sexp(al_sym("head"), al_sym("val"), sexp(nullptr)),
            sexp(al_sym("tail"), al_sym("val"), sexp(nullptr)),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("args")), int64_t{7}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{1}))),
              sexp(
                al_sym("while"),
                sexp(al_sym(">="), al_sym("j"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("arg"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("j"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{7}),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{7}),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_fatal_str",
                        sexp(
                          al_sym("call"),
                          "rt_str_append2",
                          sexp(
                            al_sym("call"),
                            "rt_str_append2",
                            sexp(al_sym("data"), "rt_d_msg_append_arg"),
                            sexp(al_sym("call"), "rt_type_name", al_sym("arg"))
                          ),
                          sexp(al_sym("data"), "rt_d_nl")
                        )
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("i"))
                )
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
                    sexp(
                      al_sym("cp"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                    ),
                    sexp(
                      al_sym("hd"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{8})
                    ),
                    sexp(
                      al_sym("nxt"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{16})
                    ),
                    sexp(
                      al_sym("node"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("tail")), int64_t{7}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("head"), al_sym("node")),
                      sexp(al_sym("set!"), al_sym("tail"), al_sym("node"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("slot"),
                          al_sym("i64"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tail")), int64_t{1}),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("slot")),
                        int64_t{0},
                        al_sym("node")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        al_sym("slot"),
                        sexp(al_sym("val->i64"), al_sym("node"))
                      ),
                      sexp(al_sym("set!"), al_sym("tail"), al_sym("node"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("last"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_variadic_arg", al_sym("args"), al_sym("av"), al_sym("lim"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("tail")), int64_t{7}),
              sexp(al_sym("ret"), al_sym("last")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("slot"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tail")), int64_t{1}),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  al_sym("last")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  al_sym("slot"),
                  sexp(al_sym("val->i64"), al_sym("last"))
                ),
                sexp(al_sym("ret"), al_sym("head"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_core_eq_self_kind",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{2})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120})
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_core_nan_cand",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{5}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            ),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fv"),
                  al_sym("f64"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv")),
                  int64_t{0},
                  int64_t{2}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120})
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Returns the tag-5 (boxed object) step of rt_core_has_nan, spliced into its scan loop: it checks f64 boxes and unboxed
/// float payloads directly and pushes NaN candidates from generic vectors onto the explicit stack.
// local
[[nodiscard]] AlVal xa_air_rt_core_has_nan_boxed_step() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("op"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{5}))
        ),
        sexp(
          al_sym("hdr"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
        ),
        sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fv"),
              al_sym("f64"),
              sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
              sexp(al_sym("break"))
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fv"),
                  al_sym("f64"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fv"),
                  al_sym("f64"),
                  sexp(
                    al_sym("f32->f64"),
                    sexp(al_sym("loadx"), al_sym("f32"), al_sym("op"), al_sym("k"), int64_t{4}, int64_t{16})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                int64_t{3}
              )
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fv"),
                  al_sym("f64"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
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
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                ),
                sexp(
                  al_sym("ec"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_core_nan_cand", al_sym("el"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ec"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ec"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("s_len"), al_sym("s_cap")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("ncap"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("s_cap"), int64_t{64}),
                            int64_t{512},
                            sexp(al_sym("shl"), al_sym("s_cap"), int64_t{1})
                          )
                        ),
                        sexp(
                          al_sym("ns"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sys"),
                            al_sym("mmap"),
                            int64_t{0},
                            sexp(al_sym("shl"), al_sym("ncap"), int64_t{3}),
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
                          sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                          sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("ns")),
                        sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
                        sexp(al_sym("shl"), al_sym("s_len"), int64_t{3})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("s_cap"), int64_t{64}),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("munmap"),
                          al_sym("s_ptr"),
                          sexp(al_sym("shl"), al_sym("s_cap"), int64_t{3})
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("s_ptr"), al_sym("ns")),
                      sexp(al_sym("set!"), al_sym("s_cap"), al_sym("ncap"))
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
                    al_sym("s_len"),
                    int64_t{8},
                    int64_t{0},
                    al_sym("el")
                  ),
                  sexp(al_sym("set!"), al_sym("s_len"), sexp(al_sym("+"), al_sym("s_len"), int64_t{1}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      )
    )
  );
}

/// Core pair and list routines rt_core_has_nan (part 4 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_4() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_core_has_nan",
      sexp(sexp(al_sym("root_w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("v_ptr"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
          ),
          sexp(
            al_sym("s_ptr"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
          ),
          sexp(al_sym("v_cap"), al_sym("i64"), int64_t{64}),
          sexp(al_sym("v_len"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("s_cap"), al_sym("i64"), int64_t{64}),
          sexp(al_sym("s_len"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("root_w")),
          sexp(al_sym("res"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("zi"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("zi"), int64_t{64}),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
            al_sym("zi"),
            int64_t{8},
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("s_len"), int64_t{0}),
                sexp(al_sym("break"))
              ),
              sexp(al_sym("set!"), al_sym("s_len"), sexp(al_sym("-"), al_sym("s_len"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
                  al_sym("s_len"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("v_cap"), int64_t{1})),
              sexp(al_sym("hk"), al_sym("i64"), sexp(al_sym("shr"), al_sym("cur"), int64_t{3})),
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("hk"), sexp(al_sym("shr"), al_sym("hk"), int64_t{30})),
                    int64_t{-7046029254386353131LL}
                  ),
                  al_sym("mask")
                )
              ),
              sexp(al_sym("seen"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ek"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                      al_sym("idx"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ek"), al_sym("cur")),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("seen"), int64_t{1}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ek"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("set!"),
                  al_sym("idx"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("mask"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("seen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), sexp(al_sym("shl"), al_sym("v_len"), int64_t{1}), al_sym("v_cap")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ncap"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("v_cap"), int64_t{64}),
                      int64_t{512},
                      sexp(al_sym("shl"), al_sym("v_cap"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
                  sexp(
                    al_sym("nv"),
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
                    sexp(al_sym("<="), al_sym("nv"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nv"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                    sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("ri"), al_sym("v_cap")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ek"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                            al_sym("ri"),
                            int64_t{8},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("rk"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ek"), int64_t{3})),
                            sexp(
                              al_sym("rj"),
                              al_sym("i64"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("*"),
                                  sexp(al_sym("xor"), al_sym("rk"), sexp(al_sym("shr"), al_sym("rk"), int64_t{30})),
                                  int64_t{-7046029254386353131LL}
                                ),
                                al_sym("nmask")
                              )
                            )
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("nv")),
                                al_sym("rj"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("rj"),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("rj"), int64_t{1}), al_sym("nmask"))
                            )
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("nv")),
                            al_sym("rj"),
                            int64_t{8},
                            int64_t{0},
                            al_sym("ek")
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("v_cap"), int64_t{64}),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("v_ptr"),
                      sexp(al_sym("shl"), al_sym("v_cap"), int64_t{3})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("v_ptr"), al_sym("nv")),
                  sexp(al_sym("set!"), al_sym("v_cap"), al_sym("ncap")),
                  sexp(
                    al_sym("set!"),
                    al_sym("idx"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("*"),
                        sexp(al_sym("xor"), al_sym("hk"), sexp(al_sym("shr"), al_sym("hk"), int64_t{30})),
                        int64_t{-7046029254386353131LL}
                      ),
                      al_sym("nmask")
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                        al_sym("idx"),
                        int64_t{8},
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("idx"),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("nmask"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
              al_sym("idx"),
              int64_t{8},
              int64_t{0},
              al_sym("cur")
            ),
            sexp(al_sym("set!"), al_sym("v_len"), sexp(al_sym("+"), al_sym("v_len"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("cur"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("op"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("hd"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                  ),
                  sexp(
                    al_sym("tl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                  ),
                  sexp(
                    al_sym("hc"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_core_nan_cand", al_sym("hd"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("hc"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("hc"), int64_t{1}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("s_len"), al_sym("s_cap")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("ncap"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("s_cap"), int64_t{64}),
                              int64_t{512},
                              sexp(al_sym("shl"), al_sym("s_cap"), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("ns"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sys"),
                              al_sym("mmap"),
                              int64_t{0},
                              sexp(al_sym("shl"), al_sym("ncap"), int64_t{3}),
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
                            sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                            sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), al_sym("ns")),
                          sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
                          sexp(al_sym("shl"), al_sym("s_len"), int64_t{3})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("s_cap"), int64_t{64}),
                          sexp(
                            al_sym("sys-void"),
                            al_sym("munmap"),
                            al_sym("s_ptr"),
                            sexp(al_sym("shl"), al_sym("s_cap"), int64_t{3})
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("s_ptr"), al_sym("ns")),
                        sexp(al_sym("set!"), al_sym("s_cap"), al_sym("ncap"))
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
                      al_sym("s_len"),
                      int64_t{8},
                      int64_t{0},
                      al_sym("hd")
                    ),
                    sexp(al_sym("set!"), al_sym("s_len"), sexp(al_sym("+"), al_sym("s_len"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tc_c"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_core_nan_cand", al_sym("tl"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tc_c"), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tc_c"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur"), al_sym("tl")),
                      sexp(al_sym("continue"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("continue"))
              )
            ),
            al_unquote(xa_air_rt_core_has_nan_boxed_step()),
            sexp(al_sym("set!"), al_sym("cur"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("v_cap"), int64_t{64}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("v_ptr"),
            sexp(al_sym("shl"), al_sym("v_cap"), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("s_cap"), int64_t{64}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("s_ptr"),
            sexp(al_sym("shl"), al_sym("s_cap"), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("res"), int64_t{4}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    )
  ));
}

/// Core pair and list routines rt_equal_bool through rt_equal_slow (part 5 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_5() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_equal_bool",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ca"), al_sym("val"), al_sym("a")),
          sexp(al_sym("cb"), al_sym("val"), al_sym("b"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ca"))),
              sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cb")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7}))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("t0"), int64_t{1}),
                    sexp(al_sym("!="), al_sym("t0"), int64_t{5})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sk"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_core_eq_self_kind", al_sym("wa"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sk"), int64_t{2}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("call"), "rt_core_has_nan", al_sym("wa")), int64_t{0}),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
                sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ta"), al_sym("tb")),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("oa"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                    sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                    sexp(
                      al_sym("la"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oa")), int64_t{8})
                    ),
                    sexp(
                      al_sym("lb"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("pa"), al_sym("i64"), sexp(al_sym("+"), al_sym("oa"), int64_t{16})),
                      sexp(al_sym("pb"), al_sym("i64"), sexp(al_sym("+"), al_sym("ob"), int64_t{16})),
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("la"), int64_t{8}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("la")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pa"), al_sym("k"))),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pb"), al_sym("k"))),
                                int64_t{0}
                              )
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("pa"), sexp(al_sym("-"), al_sym("la"), int64_t{8}))
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("pb"), sexp(al_sym("-"), al_sym("la"), int64_t{8}))
                              ),
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("la"), int64_t{4}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("pa")), int64_t{0})
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("pb")), int64_t{0})
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{0})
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
                                al_sym("i32"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), al_sym("pa"), sexp(al_sym("-"), al_sym("la"), int64_t{4}))
                                ),
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), al_sym("pb"), sexp(al_sym("-"), al_sym("la"), int64_t{4}))
                                ),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ba"),
                            al_sym("i8"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pa")), al_sym("k"))
                          ),
                          sexp(
                            al_sym("bb"),
                            al_sym("i8"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pb")), al_sym("k"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("zext"), al_sym("i64"), al_sym("ba")),
                            sexp(al_sym("zext"), al_sym("i64"), al_sym("bb"))
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{3}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sa"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("ca"))
                    ),
                    sexp(
                      al_sym("sb"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("cb"))
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_equal_bool", al_sym("sa"), al_sym("sb"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ha"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{1})),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("hb"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{1})),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_equal_bool", al_sym("ha"), al_sym("hb")),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("ca"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{1})
                      ),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cb"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{1})
                      ),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("continue"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                    sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                    sexp(
                      al_sym("ha"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("hb"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("suba"), al_sym("i64"), sexp(al_sym("and"), al_sym("ha"), int64_t{248})),
                    sexp(al_sym("subb"), al_sym("i64"), sexp(al_sym("and"), al_sym("hb"), int64_t{248}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("suba"), al_sym("subb")),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{216}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("f=="),
                          sexp(
                            al_sym("load"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{56}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("la"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("lb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("not"),
                              sexp(
                                al_sym("f=="),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f64"),
                                  sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                                  al_sym("k"),
                                  int64_t{8},
                                  int64_t{16}
                                ),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f64"),
                                  sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                                  al_sym("k"),
                                  int64_t{8},
                                  int64_t{16}
                                )
                              )
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{88}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("la"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("lb"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("not"),
                              sexp(
                                al_sym("f=="),
                                sexp(
                                  al_sym("f32->f64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("f32"),
                                    sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                                    al_sym("k"),
                                    int64_t{4},
                                    int64_t{16}
                                  )
                                ),
                                sexp(
                                  al_sym("f32->f64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("f32"),
                                    sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                                    al_sym("k"),
                                    int64_t{4},
                                    int64_t{16}
                                  )
                                )
                              )
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("ha"), al_sym("hb")),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("s0a"),
                            al_sym("val"),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("s0b"),
                            al_sym("val"),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                              int64_t{8}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("val->i64"), al_sym("s0a")),
                            sexp(al_sym("val->i64"), al_sym("s0b"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_equal_bool", al_sym("s0a"), al_sym("s0b")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("n"),
                            al_sym("i64"),
                            sexp(
                              al_sym("shr"),
                              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("ha"), int64_t{8}), int64_t{16}),
                              int64_t{3}
                            )
                          ),
                          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("pa_c"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                              ),
                              sexp(
                                al_sym("pb_c"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("not"),
                                sexp(
                                  al_sym("f=="),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("f64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pa_c")),
                                    al_sym("k"),
                                    int64_t{8},
                                    int64_t{16}
                                  ),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("f64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pb_c")),
                                    al_sym("k"),
                                    int64_t{8},
                                    int64_t{16}
                                  )
                                )
                              ),
                              sexp(al_sym("ret"), int64_t{0})
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("suba"), int64_t{104}),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("la"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("lb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("ea"),
                              al_sym("val"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("val"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                                ),
                                al_sym("k"),
                                int64_t{8},
                                int64_t{16}
                              )
                            ),
                            sexp(
                              al_sym("eb"),
                              al_sym("val"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("val"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                                ),
                                al_sym("k"),
                                int64_t{8},
                                int64_t{16}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_equal_bool", al_sym("ea"), al_sym("eb")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_equal_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_equal_bool", al_sym("a"), al_sym("b")),
            int64_t{0}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    )
  );
}

/// Core pair and list routines rt_b_equal (part 6 of 6 of xa-air-rt-core-list-routines).
// local
[[nodiscard]] AlVal xa_air_rt_core_list_part_6() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_equal",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{3}), int64_t{1}),
              sexp(al_sym("ret"), sexp(al_sym("true")))
            ),
            sexp(al_sym("tailcall"), "rt_equal_slow", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("wa"), al_sym("wb")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("tailcall"), "rt_equal_slow", al_sym("a"), al_sym("b"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("la"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    al_sym("la"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{6})
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("la"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("la"), int64_t{8}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("diff"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xor"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                        )
                      ),
                      sexp(
                        al_sym("mask"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shr"),
                          int64_t{-1},
                          sexp(al_sym("shl"), sexp(al_sym("-"), int64_t{8}, al_sym("la")), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("diff"), al_sym("mask")), int64_t{0}),
                        sexp(al_sym("true")),
                        sexp(nullptr)
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("la"), int64_t{16}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xor"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                        )
                      ),
                      sexp(
                        al_sym("d1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                            int64_t{6}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                            int64_t{6}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("or"), al_sym("d0"), al_sym("d1")), int64_t{0}),
                        sexp(al_sym("true")),
                        sexp(nullptr)
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("x86-64"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pa"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{14}))
                        ),
                        sexp(
                          al_sym("pb"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{14}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("la"), int64_t{32}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("select"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                    )
                                  )
                                )
                              ),
                              int64_t{65535}
                            ),
                            sexp(al_sym("true")),
                            sexp(nullptr)
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("la"), int64_t{64}),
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
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                      al_sym("pa"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{64})
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                      al_sym("pb"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{64})
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                      al_sym("pa"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                      al_sym("pb"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                    )
                                  )
                                )
                              ),
                              int64_t{4294967295LL}
                            ),
                            sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("k"),
                                al_sym("i64"),
                                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("la"), int64_t{1}), int64_t{6})
                              )
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("!="),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("vmask"),
                                      sexp(
                                        al_sym("veq"),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                          al_sym("pa"),
                                          int64_t{0}
                                        ),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                          al_sym("pb"),
                                          int64_t{0}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("vmask"),
                                      sexp(
                                        al_sym("veq"),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                          al_sym("pa"),
                                          int64_t{32}
                                        ),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                          al_sym("pb"),
                                          int64_t{32}
                                        )
                                      )
                                    )
                                  ),
                                  int64_t{4294967295LL}
                                ),
                                sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
                              ),
                              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
                              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
                              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                            )
                          ),
                          sexp(al_sym("vzeroupper")),
                          sexp(al_sym("ret"), sexp(al_sym("true")))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pa"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                ),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pb"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                )
                              )
                            ),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pa"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                ),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pb"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                )
                              )
                            )
                          ),
                          int64_t{65535}
                        ),
                        sexp(al_sym("ret"), sexp(nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("k"),
                            al_sym("i64"),
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("la"), int64_t{1}), int64_t{5})
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{0}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{16}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{16}
                                    )
                                  )
                                )
                              ),
                              int64_t{65535}
                            ),
                            sexp(al_sym("ret"), sexp(nullptr))
                          ),
                          sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                        )
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("true")))
                    )
                  ),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pa"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{14}))
                        ),
                        sexp(
                          al_sym("pb"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{14}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("la"), int64_t{32}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("select"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("vred"),
                                al_sym("max"),
                                sexp(
                                  al_sym("vadd"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{0}
                                    )
                                  ),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                    )
                                  )
                                )
                              ),
                              int64_t{-2}
                            ),
                            sexp(al_sym("true")),
                            sexp(nullptr)
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("vred"),
                            al_sym("max"),
                            sexp(
                              al_sym("vadd"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pa"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                ),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pb"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{32})
                                )
                              ),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pa"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                ),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("pb"),
                                  sexp(al_sym("-"), al_sym("la"), int64_t{16})
                                )
                              )
                            )
                          ),
                          int64_t{-2}
                        ),
                        sexp(al_sym("ret"), sexp(nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("k"),
                            al_sym("i64"),
                            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("la"), int64_t{1}), int64_t{5})
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("vred"),
                                al_sym("max"),
                                sexp(
                                  al_sym("vadd"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{0}
                                    )
                                  ),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pa"),
                                      int64_t{16}
                                    ),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("pb"),
                                      int64_t{16}
                                    )
                                  )
                                )
                              ),
                              int64_t{-2}
                            ),
                            sexp(al_sym("ret"), sexp(nullptr))
                          ),
                          sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                        )
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("true")))
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), al_sym("la"), int64_t{32}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14}),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                            ),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{22}),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{22})
                            ),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                int64_t{-2}
                              ),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                int64_t{-2}
                              )
                            ),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                int64_t{6}
                              ),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                int64_t{6}
                              )
                            )
                          ),
                          sexp(al_sym("true")),
                          sexp(nullptr)
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("la"), int64_t{8}))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("u<"), al_sym("k"), al_sym("lim")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("k"))),
                              int64_t{14}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("k"))),
                              int64_t{14}
                            )
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("lim"))),
                              int64_t{14}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("lim"))),
                              int64_t{14}
                            )
                          ),
                          sexp(al_sym("true")),
                          sexp(nullptr)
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
              sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sub"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    al_sym("sub"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                      int64_t{248}
                    )
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{248})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("n"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      al_sym("n"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("nb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("shl"),
                          al_sym("n"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                            int64_t{3},
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                              int64_t{2},
                              int64_t{0}
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_eq_bytes_val",
                      sexp(al_sym("+"), al_sym("wa"), int64_t{11}),
                      al_sym("nb"),
                      sexp(al_sym("+"), al_sym("wb"), int64_t{11}),
                      al_sym("nb")
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("shr"), int64_t{98}, al_sym("ta")), int64_t{1}),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("tailcall"), "rt_equal_slow", al_sym("a"), al_sym("b"))
        )
      )
    )
  );
}

/// Returns M4a core pair/list routines (cons, car, cdr, length, nth, elt, reverse, list, append, equal).
[[nodiscard]] AlVal xa_air_rt_core_list_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_list_part_6();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_list_part_5(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_list_part_4(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_core_list_part_3(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_core_list_part_2(), _x_th_4);
  return xa_append_fast(xa_air_rt_core_list_part_1(), _x_th_5);
}

/// Concatenates all six M4a core portable runtime routine groups in canonical order.
[[nodiscard]] AlVal xa_air_rt_core_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_core_vec_io_routines();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_core_str_routines(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_core_list_routines(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_core_num_routines(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_core_gc_routines(), _x_th_4);
  return xa_append_fast(xa_air_rt_core_io_err_routines(), _x_th_5);
}

/// Lowers the standalone M4a core runtime module (xa_rt_core) for a given target architecture.
[[nodiscard]] AlVal xa_air_rt_core_mod(auto target) {
  const auto forms = xa_append_fast(xa_air_rt_core_data(), xa_air_rt_core_routines());
  return xa_air_rt_lower_mod("xa_rt_core", forms, target);
}

/// AVX2 byte-range equality (`rt_w1x_eq_bytes_avx_val`) and SIMD 64-bit word fill (`rt_w1x_fill64`).
[[nodiscard]] AlVal xa_air_rt_w1d_simd_extra_a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_eq_bytes_avx_val",
      sexp(
        sexp(al_sym("a"), al_sym("ptr")),
        sexp(al_sym("b"), al_sym("ptr")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("x64-hw-leaf")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ae"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("a"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
              ),
              sexp(
                al_sym("be"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("b"), sexp(al_sym("-"), al_sym("n"), int64_t{32}))
              ),
              sexp(
                al_sym("z"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i8"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          al_sym("a"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          al_sym("b"),
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{1}
                  ),
                  int64_t{32}
                ),
                int64_t{0}
              ),
              sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("adv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    int64_t{32},
                    sexp(al_sym("and"), sexp(al_sym("ptr->i64"), al_sym("a")), int64_t{31})
                  )
                ),
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("adv")))
              ),
              sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), al_sym("adv"))),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), al_sym("adv"))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("rem"), int64_t{256}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{128})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">="), al_sym("rem"), int64_t{256}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("m0"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{-128}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{-128}
                              )
                            ),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{-96}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{-96}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("m1"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{-64}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{-64}
                              )
                            ),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{-32}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{-32}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("m01"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          sexp(al_sym("vor"), al_sym("m0"), al_sym("m1"))
                        ),
                        sexp(
                          al_sym("m2"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{32}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{32}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("m3"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{64}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{64}
                              )
                            ),
                            sexp(
                              al_sym("vxor"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("a"),
                                int64_t{96}
                              ),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("b"),
                                int64_t{96}
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("vmask"),
                                sexp(
                                  al_sym("veq"),
                                  sexp(al_sym("vor"), al_sym("m01"), sexp(al_sym("vor"), al_sym("m2"), al_sym("m3"))),
                                  al_sym("z")
                                )
                              ),
                              int64_t{1}
                            ),
                            int64_t{32}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{256}))
                  ),
                  sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{-128})),
                  sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{-128}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">="), al_sym("rem"), int64_t{32}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                              al_sym("a"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                              al_sym("b"),
                              int64_t{0}
                            )
                          )
                        ),
                        int64_t{1}
                      ),
                      int64_t{32}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
                ),
                sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                              al_sym("ae"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                              al_sym("be"),
                              int64_t{0}
                            )
                          )
                        ),
                        int64_t{1}
                      ),
                      int64_t{32}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), sexp(nullptr)))
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes_val",
            sexp(al_sym("ptr->i64"), al_sym("a")),
            al_sym("n"),
            sexp(al_sym("ptr->i64"), al_sym("b")),
            al_sym("n")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_eq_bytes_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("i64")),
        sexp(al_sym("pb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("select"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("call"),
                "rt_w1x_eq_bytes_avx_val",
                sexp(al_sym("i64->ptr"), al_sym("pa")),
                sexp(al_sym("i64->ptr"), al_sym("pb")),
                al_sym("n")
              )
            ),
            int64_t{7}
          ),
          int64_t{0},
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1x_fill64",
      sexp(
        sexp(al_sym("dp"), al_sym("ptr")),
        sexp(al_sym("nw"), al_sym("i64")),
        sexp(al_sym("w64"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("nw"), int64_t{16}),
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
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("v"),
                  sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), al_sym("w64"))
                ),
                sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nw"), int64_t{4}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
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
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("k"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("nw"), int64_t{2}), int64_t{3})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                  al_sym("dp"),
                  int64_t{0},
                  al_sym("v")
                ),
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              ),
              sexp(al_sym("vzeroupper")),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("nw"), int64_t{3})),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}), al_sym("w64"))
              ),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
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
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("k"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("nw"), int64_t{1}), int64_t{3})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                al_sym("dp"),
                int64_t{0},
                al_sym("v")
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{1}), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64"))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i64"), int64_t{2}), al_sym("w64"))
              ),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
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
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("k"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("nw"), int64_t{1}), int64_t{3})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{2}),
                al_sym("dp"),
                int64_t{0},
                al_sym("v")
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{1}), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64"))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nw"), int64_t{2}))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("w64")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("w64")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("w64")),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("nw"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("w64")),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    )
  );
}

/// AVX2 exact 128-bit i64-vec sum kernel (`rt_w1x_i64_sum_avx`): sums sign-extended lo32/hi32 lanes via vpmovsxdq +
/// vpaddq and counts negative low halves via vmovmskps + popcnt, then folds to an inline fixnum or BigInt.
[[nodiscard]] AlVal xa_air_rt_w1d_simd_extra_b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1x_i64_sum_avx",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s0"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s1"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s2"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(
                al_sym("s3"),
                sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))
              ),
              sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{4})),
              sexp(al_sym("neg_cnt"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("m0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("c"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("c"),
                            int64_t{32}
                          )
                        ),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("m1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          al_sym("c"),
                          int64_t{64}
                        )
                      ),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("c"),
                            int64_t{96}
                          )
                        ),
                        int64_t{8}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("neg_cnt"),
                  sexp(
                    al_sym("+"),
                    al_sym("neg_cnt"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("or"), al_sym("m0"), sexp(al_sym("shl"), al_sym("m1"), int64_t{16})),
                        int64_t{1431655765}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{64}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{80}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{96}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("s3"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      al_sym("c"),
                      int64_t{112}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{8}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("c"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                              al_sym("c"),
                              int64_t{32}
                            )
                          ),
                          int64_t{8}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("neg_cnt"),
                    sexp(
                      al_sym("+"),
                      al_sym("neg_cnt"),
                      sexp(al_sym("popcnt"), sexp(al_sym("and"), al_sym("m0"), int64_t{21845}))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s0"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s1"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s2"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s2"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{32}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s3"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s3"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{48}
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{64}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("neg_cnt"),
                  sexp(
                    al_sym("+"),
                    al_sym("neg_cnt"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("c"),
                            int64_t{0}
                          )
                        ),
                        int64_t{85}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s0"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s1"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("s1"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        al_sym("c"),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{32}))
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
              al_sym("buf"),
              int64_t{0},
              sexp(
                al_sym("vadd"),
                sexp(al_sym("vadd"), al_sym("s0"), al_sym("s1")),
                sexp(al_sym("vadd"), al_sym("s2"), al_sym("s3"))
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("sh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{8}),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{24})
                    ),
                    al_sym("neg_cnt")
                  )
                ),
                sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{3}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("sl"),
                  sexp(
                    al_sym("+"),
                    al_sym("sl"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("sh"),
                  sexp(
                    al_sym("+"),
                    al_sym("sh"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{4})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("ptr+"), al_sym("c"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("l1"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sh"), int64_t{32})),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("+"), al_sym("l1"), al_sym("sl"))),
                  sexp(
                    al_sym("hi"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("sar"), al_sym("sh"), int64_t{32}),
                        sexp(al_sym("sar"), al_sym("sl"), int64_t{63})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("lo"), al_sym("l1")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("hi"), sexp(al_sym("sar"), al_sym("lo"), int64_t{63})),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("sx"), al_sym("i64"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("sx"), int64_t{3}), al_sym("lo")),
                      sexp(al_sym("ret"), sexp(al_sym("fix-word"), al_sym("sx")))
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1d_i128_to_val", al_sym("lo"), al_sym("hi"))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0})))
      )
    )
  );
}

