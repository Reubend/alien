// [Alien pure view (cpp) | 5 fns, 0 structs | 0 effectful]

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

/// Return the 5-byte machine encoding of `wrgsbase rdx` (F3 48 0F AE DA).
// local
[[nodiscard]] AlVal xa_acr_x64_wrgsbase_rdx_bytes() {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{243}),
    al_bytes_byte(int64_t{72}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{174}),
    al_bytes_byte(int64_t{218})
  ));
}

/// Emit forward normalized Alien x86-64 assembler IR for rt_acr_ctx_switch(rdi=out_sp_ptr, rsi=in_sp, rdx=in_tc).
[[nodiscard]] AlVal xa_acr_x64_switch_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_ctx_switch"),
    test_rr(int64_t{7}, int64_t{7}),
    jcc("e", "rt_acr_ctx_switch.fail"),
    test_rr(int64_t{2}, int64_t{2}),
    jcc("e", "rt_acr_ctx_switch.fail"),
    mov_rr(int64_t{0}, int64_t{7}),
    or_rr(int64_t{0}, int64_t{2}),
    test_ri(int64_t{0}, int64_t{7}),
    jcc("ne", "rt_acr_ctx_switch.fail"),
    lea_rm(int64_t{0}, int64_t{6}, int64_t{-8}),
    lea_rm(int64_t{8}, int64_t{4}, int64_t{-8}),
    or_rr(int64_t{0}, int64_t{8}),
    test_ri(int64_t{0}, int64_t{15}),
    jcc("ne", "rt_acr_ctx_switch.fail"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{4}),
    mov_rrip(int64_t{11}, "acr_use_fsgsbase"),
    test_rr(int64_t{11}, int64_t{11}),
    jcc("e", "rt_acr_ctx_switch.prctl"),
    ascii(xa_acr_x64_wrgsbase_rdx_bytes()),
    label("rt_acr_ctx_switch.gs_done"),
    mov_rr(int64_t{4}, int64_t{6}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    ret(),
    label("rt_acr_ctx_switch.prctl"),
    mov_rr(int64_t{9}, int64_t{6}),
    mov_ri(int64_t{0}, int64_t{158}),
    mov_ri(int64_t{7}, int64_t{4097}),
    mov_rr(int64_t{6}, int64_t{2}),
    syscall(),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("ne", "rt_acr_ctx_switch.fail"),
    mov_rr(int64_t{6}, int64_t{9}),
    jmp("rt_acr_ctx_switch.gs_done"),
    label("rt_acr_ctx_switch.fail"),
    mov_ri(int64_t{0}, int64_t{231}),
    mov_ri(int64_t{7}, int64_t{125}),
    syscall(),
    jmp("rt_acr_ctx_switch.fail")
  ));
}

/// Emit forward normalized x86-64 IR for the tc-r15 rt_acr_ctx_switch (x86-64 Android): the same contract checks and
/// saved frame, but the incoming TC is installed by `mov r15, rdx` after the callee-save restore instead of a GS base
/// write, so it never executes wrgsbase, arch_prctl or any %gs access (Bionic owns the thread's TLS).
[[nodiscard]] AlVal xa_acr_x64_switch_ir_r15() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_ctx_switch"),
    test_rr(int64_t{7}, int64_t{7}),
    jcc("e", "rt_acr_ctx_switch.fail"),
    test_rr(int64_t{2}, int64_t{2}),
    jcc("e", "rt_acr_ctx_switch.fail"),
    mov_rr(int64_t{0}, int64_t{7}),
    or_rr(int64_t{0}, int64_t{2}),
    test_ri(int64_t{0}, int64_t{7}),
    jcc("ne", "rt_acr_ctx_switch.fail"),
    lea_rm(int64_t{0}, int64_t{6}, int64_t{-8}),
    lea_rm(int64_t{8}, int64_t{4}, int64_t{-8}),
    or_rr(int64_t{0}, int64_t{8}),
    test_ri(int64_t{0}, int64_t{15}),
    jcc("ne", "rt_acr_ctx_switch.fail"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{4}),
    mov_rr(int64_t{4}, int64_t{6}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_rr(int64_t{15}, int64_t{2}),
    ret(),
    label("rt_acr_ctx_switch.fail"),
    mov_ri(int64_t{0}, int64_t{231}),
    mov_ri(int64_t{7}, int64_t{125}),
    syscall(),
    jmp("rt_acr_ctx_switch.fail")
  ));
}

/// Emit forward normalized x86-64 IR for rt_acr_ctx_trampoline, which invokes a fresh context entry_fn
/// with SysV 16-byte stack alignment and fail-stops deterministically if entry_fn ever returns.
[[nodiscard]] AlVal xa_acr_x64_trampoline_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_ctx_trampoline"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{8}),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("e", "rt_acr_ctx_trampoline.trap"),
    call_r(int64_t{0}),
    label("rt_acr_ctx_trampoline.trap"),
    mov_ri(int64_t{0}, int64_t{231}),
    mov_ri(int64_t{7}, int64_t{124}),
    syscall(),
    jmp("rt_acr_ctx_trampoline.trap")
  ));
}

/// Emit forward normalized x86-64 IR for rt_acr_ctx_init_frame(rdi=stack_top, rsi=entry_fn, rdx=hp, rcx=hl)
/// returning saved_rsp (stack_top - 72, 8 mod 16) in rax, or fail-stopping with exit code 125 on bad inputs.
[[nodiscard]] AlVal xa_acr_x64_init_frame_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_ctx_init_frame"),
    test_rr(int64_t{7}, int64_t{7}),
    jcc("e", "rt_acr_ctx_init_frame.fail"),
    test_ri(int64_t{7}, int64_t{15}),
    jcc("ne", "rt_acr_ctx_init_frame.fail"),
    test_rr(int64_t{6}, int64_t{6}),
    jcc("e", "rt_acr_ctx_init_frame.fail"),
    mov_mr(int64_t{7}, int64_t{-8}, int64_t{6}),
    mov_ri(int64_t{8}, int64_t{0}),
    mov_mr(int64_t{7}, int64_t{-16}, int64_t{8}),
    lea_rip(int64_t{9}, "rt_acr_ctx_trampoline"),
    mov_mr(int64_t{7}, int64_t{-24}, int64_t{9}),
    mov_mr(int64_t{7}, int64_t{-32}, int64_t{8}),
    mov_ri(int64_t{10}, int64_t{7}),
    mov_mr(int64_t{7}, int64_t{-40}, int64_t{10}),
    mov_mr(int64_t{7}, int64_t{-48}, int64_t{2}),
    mov_mr(int64_t{7}, int64_t{-56}, int64_t{1}),
    mov_mr(int64_t{7}, int64_t{-64}, int64_t{10}),
    mov_mr(int64_t{7}, int64_t{-72}, int64_t{10}),
    lea_rm(int64_t{0}, int64_t{7}, int64_t{-72}),
    ret(),
    label("rt_acr_ctx_init_frame.fail"),
    mov_ri(int64_t{0}, int64_t{231}),
    mov_ri(int64_t{7}, int64_t{125}),
    syscall(),
    jmp("rt_acr_ctx_init_frame.fail")
  ));
}

