// [Alien pure view (cpp) | 10 fns, 0 structs | 0 effectful]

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

/// Emit a syscall-free switch preserving AAPCS64/Alien callee-saves and updating both x28 and TPIDR_EL0.
/// Validate before touching either stack or TC; restore d8..d15 with paired loads.
[[nodiscard]] AlVal xa_acr_a64_switch_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_switch"),
    al_list(al_sym("lbl"), "rt_acr_ctx_switch"),
    al_list(al_sym("cbz"), int64_t{0}, "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("cbz"), int64_t{1}, "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("cbz"), int64_t{2}, "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("orr-r"), int64_t{9}, int64_t{0}, int64_t{2}),
    al_list(al_sym("tst-bm"), int64_t{9}, int64_t{0}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{31}),
    al_list(al_sym("orr-r"), int64_t{9}, int64_t{9}, int64_t{1}),
    al_list(al_sym("tst-bm"), int64_t{9}, int64_t{0}, int64_t{3}),
    al_list(al_sym("bcond"), "ne", "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-20}),
    al_list(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{2}),
    al_list(al_sym("stp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{4}),
    al_list(al_sym("stp-off"), int64_t{23}, int64_t{24}, int64_t{31}, int64_t{6}),
    al_list(al_sym("stp-off"), int64_t{25}, int64_t{26}, int64_t{31}, int64_t{8}),
    al_list(al_sym("stp-off"), int64_t{27}, int64_t{31}, int64_t{31}, int64_t{10}),
    al_list(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{12}),
    al_list(al_sym("stp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{14}),
    al_list(al_sym("stp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{16}),
    al_list(al_sym("stp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{18}),
    al_list(al_sym("mov-rr"), int64_t{9}, int64_t{31}),
    al_list(al_sym("str-x"), int64_t{9}, int64_t{0}, int64_t{0}),
    al_list(al_sym("mov-rr"), int64_t{28}, int64_t{2}),
    al_list(al_sym("msr-tpidr"), int64_t{28}),
    al_list(al_sym("mov-rr"), int64_t{31}, int64_t{1}),
    al_list(al_sym("ldp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{12}),
    al_list(al_sym("ldp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{14}),
    al_list(al_sym("ldp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{16}),
    al_list(al_sym("ldp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{18}),
    al_list(al_sym("ldr-x"), int64_t{27}, int64_t{31}, int64_t{80}),
    al_list(al_sym("ldp-off"), int64_t{25}, int64_t{26}, int64_t{31}, int64_t{8}),
    al_list(al_sym("ldp-off"), int64_t{23}, int64_t{24}, int64_t{31}, int64_t{6}),
    al_list(al_sym("ldp-off"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{4}),
    al_list(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{20}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_switch.fail"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{125}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("b"), "rt_acr_a64_ctx_switch.fail")
  );
}

/// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_trampoline, which extracts (entry_fn, arg0)
/// from (x19, x20), zeroes x29 (terminal FP), initializes Alien GC root registers (x19..x22) to
/// canonical nil (7), invokes entry_fn(arg0) via blr, and fail-stops with exit_group(124) on return.
[[nodiscard]] AlVal xa_acr_a64_trampoline_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_trampoline"),
    al_list(al_sym("mov-rr"), int64_t{16}, int64_t{19}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{20}),
    al_list(al_sym("cbz"), int64_t{16}, "rt_acr_a64_ctx_trampoline.trap"),
    al_list(al_sym("movz"), int64_t{29}, int64_t{0}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}),
    al_list(al_sym("blr"), int64_t{16}),
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_trampoline.trap"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{124}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("b"), "rt_acr_a64_ctx_trampoline.trap")
  );
}

/// Emit forward AArch64 assembler IR for rt_acr_a64_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=arg0, x3=tc_ptr).
/// Validates stack_top (non-null, 16B aligned), entry_fn (non-null), and tc_ptr (non-null, 8B aligned),
/// returning 0 on invalid inputs. On valid inputs, synthesizes a 160-byte 16B-aligned frame seeding
/// x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn, x20=arg0, x21/x22=7, x26=[tc_ptr+24], x27=[tc_ptr+16],
/// x29=0, and d8..d15=0, returning init_sp in x0.
[[nodiscard]] AlVal xa_acr_a64_init_frame_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_init_frame"),
    al_list(al_sym("cbz"), int64_t{0}, "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("cbz"), int64_t{1}, "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("cbz"), int64_t{3}, "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("tst-bm"), int64_t{3}, int64_t{0}, int64_t{2}),
    al_list(al_sym("bcond"), "ne", "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("sub-i"), int64_t{9}, int64_t{0}, int64_t{160}),
    al_list(al_sym("adr-lbl"), int64_t{10}, "rt_acr_a64_ctx_trampoline"),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{10}, int64_t{9}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{1}, int64_t{2}, int64_t{9}, int64_t{2}),
    al_list(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{10}, int64_t{10}, int64_t{9}, int64_t{4}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{6}),
    al_list(al_sym("ldr-x"), int64_t{11}, int64_t{3}, int64_t{24}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{11}, int64_t{9}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{12}, int64_t{3}, int64_t{16}),
    al_list(al_sym("stp-off"), int64_t{12}, int64_t{31}, int64_t{9}, int64_t{10}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{12}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{14}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{16}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{18}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_a64_ctx_init_frame.bad"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("ret"))
  );
}

/// Emit forward AArch64 assembler IR for rt_acr_ctx_init_frame(x0=stack_top, x1=entry_fn, x2=hp, x3=hl),
/// matching the x86-64 ACR runtime 4-arg ABI used by acr-runtime.aln. Validates stack_top (non-null,
/// 16B aligned) and entry_fn (non-null), fail-stopping with exit_group(125) on invalid inputs.
/// Synthesizes a 160-byte 16B-aligned frame seeding x30=&rt_acr_a64_ctx_trampoline, x19=entry_fn,
/// x20=0, x21/x22=7, x26=hl, x27=hp, x29=0, and d8..d15=0, returning init_sp in x0.
[[nodiscard]] AlVal xa_acr_a64_rt_init_frame_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_ctx_init_frame"),
    al_list(al_sym("cbz"), int64_t{0}, "rt_acr_ctx_init_frame.fail"),
    al_list(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{3}),
    al_list(al_sym("bcond"), "ne", "rt_acr_ctx_init_frame.fail"),
    al_list(al_sym("cbz"), int64_t{1}, "rt_acr_ctx_init_frame.fail"),
    al_list(al_sym("sub-i"), int64_t{9}, int64_t{0}, int64_t{160}),
    al_list(al_sym("adr-lbl"), int64_t{10}, "rt_acr_a64_ctx_trampoline"),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{10}, int64_t{9}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{1}, int64_t{31}, int64_t{9}, int64_t{2}),
    al_list(al_sym("movz"), int64_t{10}, int64_t{7}, int64_t{0}),
    al_list(al_sym("stp-off"), int64_t{10}, int64_t{10}, int64_t{9}, int64_t{4}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{6}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{3}, int64_t{9}, int64_t{8}),
    al_list(al_sym("stp-off"), int64_t{2}, int64_t{31}, int64_t{9}, int64_t{10}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{12}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{14}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{16}),
    al_list(al_sym("stp-off"), int64_t{31}, int64_t{31}, int64_t{9}, int64_t{18}),
    al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_ctx_init_frame.fail"),
    al_list(al_sym("movz"), int64_t{0}, int64_t{125}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("b"), "rt_acr_ctx_init_frame.fail")
  );
}

/// Emit forward AArch64 assembler IR for the rt_acr_poll fast path.
/// Decrements TC+122880 (30 << 12 = 122880) in x17 and tail-branches to rt_acr_poll_slow when <= 0.
[[nodiscard]] AlVal xa_acr_a64_poll_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_poll"),
    al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}),
    al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
    al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
    al_list(al_sym("bcond"), "gt", "rt_acr_poll.ok"),
    al_list(al_sym("b"), "rt_acr_poll_slow"),
    al_list(al_sym("lbl"), "rt_acr_poll.ok"),
    al_list(al_sym("ret"))
  );
}

/// Emit forward AArch64 assembler IR for rt_acr_madvise(x0=addr, x1=len, x2=advice) -> x0 and rt_acr_sys_mremap.
/// Linux AArch64 SYS_madvise = 233, SYS_mremap = 216.
[[nodiscard]] AlVal xa_acr_a64_madvise_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_madvise"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{233}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_mremap"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{216}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret"))
  );
}

/// Release an actor pin with acquire/release exclusives; tail-call recycle on the last pin.
// local
[[nodiscard]] AlVal xa_acr_a64_desc_release_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_desc_release"),
    al_list(al_sym("add-i"), int64_t{9}, int64_t{0}, int64_t{208}),
    al_list(al_sym("lbl"), "rt_acr_desc_release.retry"),
    al_list(al_sym("ldaxr-x"), int64_t{10}, int64_t{9}),
    al_list(al_sym("sub-i"), int64_t{10}, int64_t{10}, int64_t{1}),
    al_list(al_sym("stlxr-x"), int64_t{11}, int64_t{10}, int64_t{9}),
    al_list(al_sym("cbnz"), int64_t{11}, "rt_acr_desc_release.retry"),
    al_list(al_sym("cbnz"), int64_t{10}, "rt_acr_desc_release.done"),
    al_list(al_sym("b"), "rt_acr_desc_recycle"),
    al_list(al_sym("lbl"), "rt_acr_desc_release.done"),
    al_list(al_sym("ret"))
  );
}

/// Prepend the exact number of zero pairs for one region, with no clear-loop overhead.
// local
[[nodiscard]] AlVal xa_acr_a64_clear_pairs(auto reg, auto n, auto tail) {
  if (n == int64_t{0}) {
    return tail;
  } else {
    return xa_acr_a64_clear_pairs(
      reg,
      (n - int64_t{1}),
      al_cons(al_list(
        al_sym("stp-off"),
        int64_t{31},
        int64_t{31},
        reg,
        (int64_t{2} * (n - int64_t{1}))
      ), tail)
    );
  }
}

/// Clear a retired descriptor or only the live control/root regions of a TC before reuse.
// local
[[nodiscard]] AlVal xa_acr_a64_clear_ir() {
  [[maybe_unused]] const auto _x_th_1 = sexp(sexp(al_sym("ret")));
  [[maybe_unused]] const auto _x_th_2 = xa_acr_a64_clear_pairs(int64_t{1}, int64_t{8}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i12"), int64_t{1}, int64_t{0}, int64_t{30}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{1}, int64_t{160}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_acr_a64_clear_pairs(int64_t{1}, int64_t{10}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i12"), int64_t{1}, int64_t{0}, int64_t{17}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_acr_a64_clear_pairs(int64_t{1}, int64_t{4}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4032}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i12"), int64_t{1}, int64_t{0}, int64_t{15}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_acr_a64_clear_pairs(int64_t{1}, int64_t{2}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1952}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-i12"), int64_t{1}, int64_t{0}, int64_t{15}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_acr_a64_clear_pairs(int64_t{0}, int64_t{32}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("lbl"), "rt_acr_clear_tc"), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ret")), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_acr_a64_clear_pairs(int64_t{0}, int64_t{16}, _x_th_15);
  return al_cons(sexp(al_sym("lbl"), "rt_acr_clear_desc"), _x_th_16);
}

/// Combine switch, polling, descriptor lifetime, and memory syscall stubs for the native backend.
[[nodiscard]] AlVal xa_acr_a64_switch_runtime_ir() {
  return xa_append_fast(
    xa_acr_a64_switch_ir(),
    xa_append_fast(
      xa_acr_a64_trampoline_ir(),
      xa_append_fast(
        xa_acr_a64_rt_init_frame_ir(),
        xa_append_fast(
          xa_acr_a64_poll_ir(),
          xa_append_fast(
            xa_acr_a64_desc_release_ir(),
            xa_append_fast(xa_acr_a64_clear_ir(), xa_acr_a64_madvise_ir())
          )
        )
      )
    )
  );
}

