// [Alien pure view (cpp) | 20 fns, 0 structs | 0 effectful]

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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}

[[nodiscard]] AlVal xa_be_leaf_fx_join(auto xs, auto acc);

/// Join AIR lines into one `(air-module m ...)` text.
[[nodiscard]] AlVal xa_be_leaf_fx_mod(auto lines) {
  return al_cat("(air-module m ", xa_be_leaf_fx_join(lines, ""), ")");
}

[[nodiscard]] AlVal xa_be_leaf_fx_join(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_fx_join(al_tail(xs), al_cat(acc, al_head(xs), " "));
  }
}

/// `pkt-parse` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_pkt() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func pkt-parse ((p val) (out val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val) (out val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_3 ()",
      "      (= (l_4 i64) (l.val.bits out))",
      "      (= (l_5 i64) (l.and l_4 (i 7)))",
      "      (= (mgk6 b1) (l.eq l_5 (i 0)))",
      "      (br mgk6 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk8 b1) (l.eq l_5 (i 6)))",
      "      (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (= (v12 val) (h.const (i 0)) (facts fix))",
      "      (= (l_10 b1) (l.eq l_1 (i 0)))",
      "      (br l_10 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_11 b1) (l.gt l_0 (i 0)))",
      "      (br l_11 and_12 els_11))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_12 val) (call.rt (sym rt_b_gt) p v12))",
      "      (= (l_13 i64) (l.val.bits l_12))",
      "      (= (l_14 b1) (l.ne l_13 (i 7)))",
      "      (br l_14 and_12 els_11))",
      "    (block and_12 ()",
      "      (= (v14 val) (h.const (i 0)) (facts fix))",
      "      (= (l_15 i64) (l.val.bits out))",
      "      (= (l_16 i64) (l.and l_15 (i 7)))",
      "      (= (l_17 b1) (l.eq l_16 (i 0)))",
      "      (br l_17 lb_3 lb_4))",
      "    (block lb_3 ()",
      "      (= (l_18 b1) (l.gt l_15 (i 0)))",
      "      (br l_18 thn_10 els_11))",
      "    (block lb_4 ()",
      "      (attrs cold)",
      "      (= (l_19 val) (call.rt (sym rt_b_gt) out v14))",
      "      (= (l_20 i64) (l.val.bits l_19))",
      "      (= (l_21 b1) (l.ne l_20 (i 7)))",
      "      (br l_21 thn_10 els_11))",
      "    (block thn_10 ()",
      "      (= (v16 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm17 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc18 b1) (l.eq sbm17 (i 2)))",
      "      (br sbc18 ffcl_13 sbo_15))",
      "    (block sbo_15 ()",
      "      (= (fpw19 i64) (l.val.bits p))",
      "      (= (fpt20 i64) (l.and fpw19 (i 7)))",
      "      (= (fpf21 b1) (l.eq fpt20 (i 0)))",
      "      (br fpf21 ffp_16 ffcl_13))",
      "    (block ffp_16 ()",
      "      (= (fpp22 b1) (l.gt fpw19 (i 0)))",
      "      (br fpp22 ffo_17 ffcl_13))",
      "    (block ffo_17 ()",
      "      (= (ffb28 i64) (l.shr fpw19 (i 3)))",
      "      (= (ffp29 ptr) (l.i64.to.ptr ffb28) (cap ffi))",
      "      (= (ffb31 i8) (l.load (type i8) ffp29 (i 0)))",
      "      (= (ffz32 i64) (l.zext (type i64) ffb31))",
      "      (= (ffh33 i64) (l.shl ffz32 (i 3)))",
      "      (= (ffx34 val) (l.fix.word ffh33) (attr tag0 t))",
      "      (jump ffjn_14 ffx34))",
      "    (block ffcl_13 ()",
      "      (attrs cold)",
      "      (= (ffc35 val) (call.rt (sym rt_ffi_read_u8) p v16) (facts fix) (cap ffi))",
      "      (jump ffjn_14 ffc35))",
      "    (block ffjn_14 ((ffr_36 val))",
      "      (= (v37 val) (h.const (i 1)) (facts fix))",
      "      (= (fpw40 i64) (l.val.bits p))",
      "      (= (fpt41 i64) (l.and fpw40 (i 7)))",
      "      (= (fpf42 b1) (l.eq fpt41 (i 0)))",
      "      (br fpf42 ffp_23 ffcl_20))",
      "    (block ffp_23 ()",
      "      (= (fsu47 i64) (l.add fpw40 (i 8)))",
      "      (= (fsk48 b1) (l.gt fsu47 (i 0)))",
      "      (br fsk48 fff_26 ffcl_20))",
      "    (block fff_26 ()",
      "      (= (ffb49 i64) (l.shr fpw40 (i 3)))",
      "      (= (ffp50 ptr) (l.i64.to.ptr ffb49) (cap ffi))",
      "      (= (ffw52 i32) (l.load (type i32) ffp50 (i 1)))",
      "      (= (ffbs53 i32) (l.bswap ffw52))",
      "      (= (ffz54 i64) (l.zext (type i64) ffbs53))",
      "      (= (ffh55 i64) (l.shl ffz54 (i 3)))",
      "      (= (ffx56 val) (l.fix.word ffh55) (attr tag0 t))",
      "      (jump ffjn_21 ffx56))",
      "    (block ffcl_20 ()",
      "      (attrs cold)",
      "      (= (ffc57 val) (call.rt (sym rt_ffi_read_u32_be) p v37) (facts fix) (cap ffi))",
      "      (jump ffjn_21 ffc57))",
      "    (block ffjn_21 ((ffr_58 val))",
      "      (= (v59 val) (h.const (i 0)) (facts fix))",
      "      (= (l_22 i64) (l.val.bits ffr_36))",
      "      (= (l_23 i64) (l.val.bits ffr_58))",
      "      (= ((l_24 i64) (l_25 b1)) (l.add.ovf l_22 l_23))",
      "      (br l_25 lb_7 lb_6))",
      "    (block lb_6 ()",
      "      (= (l_26 val) (l.fix.word l_24) (attr tag0 t))",
      "      (jump lb_8 l_26))",
      "    (block lb_7 ()",
      "      (attrs cold)",
      "      (= (l_27 val) (call.rt (sym rt_add2) ffr_36 ffr_58))",
      "      (jump lb_8 l_27))",
      "    (block lb_8 ((v60 val))",
      "      (= (fpw63 i64) (l.val.bits out))",
      "      (= (fpt64 i64) (l.and fpw63 (i 7)))",
      "      (= (fpf65 b1) (l.eq fpt64 (i 0)))",
      "      (br fpf65 ffp_30 ffcl_27))",
      "    (block ffp_30 ()",
      "      (= (fpp66 b1) (l.gt fpw63 (i 0)))",
      "      (br fpp66 ffo_31 ffcl_27))",
      "    (block ffo_31 ()",
      "      (= (fvw72 i64) (l.val.bits v60))",
      "      (= (fvt73 i64) (l.and fvw72 (i 7)))",
      "      (= (fvf74 b1) (l.eq fvt73 (i 0)))",
      "      (br fvf74 ffv_34 ffcl_27))",
      "    (block ffv_34 ()",
      "      (= (ffb75 i64) (l.shr fpw63 (i 3)))",
      "      (= (ffp76 ptr) (l.i64.to.ptr ffb75) (cap ffi))",
      "      (= (ffi78 i64) (l.sar fvw72 (i 3)))",
      "      (l.store (type i64) ffp76 (i 0) ffi78)",
      "      (= (v79 val) (h.const nil) (facts (tag 7)))",
      "      (jump ffjn_28 v79))",
      "    (block ffcl_27 ()",
      "      (attrs cold)",
      "      (= (ffc80 val) (call.rt (sym rt_ffi_write_i64) out v59 v60) (facts (tag 7)) (cap ffi))",
      "      (jump ffjn_28 ffc80))",
      "    (block ffjn_28 ((ffr_81 val))",
      "      (= (v82 val) (h.const (i 1)) (facts fix))",
      "      (ret v82))",
      "    (block els_11 ()",
      "      (= (v83 val) (h.const (i -1)) (facts fix))",
      "      (ret v83)))"
    )
  );
}

/// `u64-mix` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_u64mix() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func u64-mix ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_3 ()",
      "      (= (l_4 i64) (l.val.bits b))",
      "      (= (l_5 i64) (l.and l_4 (i 7)))",
      "      (= (mgk6 b1) (l.eq l_5 (i 0)))",
      "      (br mgk6 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk8 b1) (l.eq l_5 (i 6)))",
      "      (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (= (l_11 b1) (l.eq l_1 (i 0)))",
      "      (br l_11 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_12 i64) (l.sar l_0 (i 3)))",
      "      (jump lb_2 l_12))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a))",
      "      (jump lb_2 l_13))",
      "    (block lb_2 ((l_8 i64))",
      "      (= (l_15 i64) (l.val.bits b))",
      "      (= (l_16 i64) (l.and l_15 (i 7)))",
      "      (= (l_17 b1) (l.eq l_16 (i 0)))",
      "      (br l_17 lb_3 lb_4))",
      "    (block lb_3 ()",
      "      (= (l_18 i64) (l.sar l_15 (i 3)))",
      "      (jump lb_5 l_18))",
      "    (block lb_4 ()",
      "      (attrs cold)",
      "      (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b))",
      "      (jump lb_5 l_19))",
      "    (block lb_5 ((l_14 i64))",
      "      (= (l_20 i64) (l.add l_8 l_14))",
      "      (= (l_21 i64) (l.shl l_20 (i 13)))",
      "      (= (l_22 i64) (l.shr l_20 (i 51)))",
      "      (= (l_23 i64) (l.or l_21 l_22))",
      "      (= (l_24 i64) (l.mul l_23 (i -7046029254386353131)))",
      "      (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) l_24))",
      "      (ret r16)))"
    )
  );
}

/// `add1-int-pure` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_add1() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func add1-int-pure ((x val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((x val))",
      "      (= (l_0 i64) (l.val.bits x))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 1)) (facts fix))",
      "      (= (l_6 b1) (l.eq l_1 (i 0)))",
      "      (br l_6 lb_3 lb_1))",
      "    (block lb_3 ()",
      "      (= ((l_7 i64) (l_8 b1)) (l.add.ovf l_0 (i 8)))",
      "      (br l_8 lb_1 lb_0))",
      "    (block lb_0 ()",
      "      (= (l_9 val) (l.fix.word l_7) (attr tag0 t))",
      "      (jump lb_2 l_9))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_10 val) (call.rt (sym rt_add2) x v6))",
      "      (jump lb_2 l_10))",
      "    (block lb_2 ((v7 val))",
      "      (= (l_11 i64) (l.val.bits v7))",
      "      (= (l_12 i64) (l.and l_11 (i 7)))",
      "      (= (mgk9 b1) (l.eq l_12 (i 0)))",
      "      (br mgk9 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk11 b1) (l.eq l_12 (i 6)))",
      "      (br mgk11 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (ret v7)))"
    )
  );
}

/// `read-u8` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_readu8() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func read-u8 ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (l_6 b1) (l.eq l_1 (i 0)))",
      "      (br l_6 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_7 b1) (l.gt l_0 (i 0)))",
      "      (br l_7 thn_5 els_6))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_8 val) (call.rt (sym rt_b_gt) p v6))",
      "      (= (l_9 i64) (l.val.bits l_8))",
      "      (= (l_10 b1) (l.ne l_9 (i 7)))",
      "      (br l_10 thn_5 els_6))",
      "    (block thn_5 ()",
      "      (= (v8 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm9 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc10 b1) (l.eq sbm9 (i 2)))",
      "      (br sbc10 ffcl_7 sbo_9))",
      "    (block sbo_9 ()",
      "      (= (fpw11 i64) (l.val.bits p))",
      "      (= (fpt12 i64) (l.and fpw11 (i 7)))",
      "      (= (fpf13 b1) (l.eq fpt12 (i 0)))",
      "      (br fpf13 ffp_10 ffcl_7))",
      "    (block ffp_10 ()",
      "      (= (fpp14 b1) (l.gt fpw11 (i 0)))",
      "      (br fpp14 ffo_11 ffcl_7))",
      "    (block ffo_11 ()",
      "      (= (ffb20 i64) (l.shr fpw11 (i 3)))",
      "      (= (ffp21 ptr) (l.i64.to.ptr ffb20) (cap ffi))",
      "      (= (ffb23 i8) (l.load (type i8) ffp21 (i 0)))",
      "      (= (ffz24 i64) (l.zext (type i64) ffb23))",
      "      (= (ffh25 i64) (l.shl ffz24 (i 3)))",
      "      (= (ffx26 val) (l.fix.word ffh25) (attr tag0 t))",
      "      (jump ffjn_8 ffx26))",
      "    (block ffcl_7 ()",
      "      (attrs cold)",
      "      (= (ffc27 val) (call.rt (sym rt_ffi_read_u8) p v8) (facts fix) (cap ffi))",
      "      (jump ffjn_8 ffc27))",
      "    (block ffjn_8 ((ffr_28 val))",
      "      (ret ffr_28))",
      "    (block els_6 ()",
      "      (= (v29 val) (h.const (i -1)) (facts fix))",
      "      (ret v29)))"
    )
  );
}

/// `write-i32` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_writei32() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func write-i32 ((p val) (v val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val) (v val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_3 ()",
      "      (= (l_4 i64) (l.val.bits v))",
      "      (= (l_5 i64) (l.and l_4 (i 7)))",
      "      (= (mgk6 b1) (l.eq l_5 (i 0)))",
      "      (br mgk6 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk8 b1) (l.eq l_5 (i 6)))",
      "      (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (= (v12 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm13 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc14 b1) (l.eq sbm13 (i 2)))",
      "      (br sbc14 ffcl_10 sbo_12))",
      "    (block sbo_12 ()",
      "      (= (fpf17 b1) (l.eq l_1 (i 0)))",
      "      (br fpf17 ffp_13 ffcl_10))",
      "    (block ffp_13 ()",
      "      (= (fpp18 b1) (l.gt l_0 (i 0)))",
      "      (br fpp18 ffo_14 ffcl_10))",
      "    (block ffo_14 ()",
      "      (= (fvf26 b1) (l.eq l_5 (i 0)))",
      "      (br fvf26 ffv_17 ffcl_10))",
      "    (block ffv_17 ()",
      "      (= (ffi27 i64) (l.sar l_4 (i 3)))",
      "      (= (ffa28 i64) (l.add ffi27 (i 2147483648)))",
      "      (= (ffq29 b1) (l.ule ffa28 (i 6442450943)))",
      "      (br ffq29 ffok_18 ffcl_10))",
      "    (block ffok_18 ()",
      "      (= (ffb30 i64) (l.shr l_0 (i 3)))",
      "      (= (ffp31 ptr) (l.i64.to.ptr ffb30) (cap ffi))",
      "      (= (ffw33 i32) (l.trunc (type i32) ffi27))",
      "      (l.store (type i32) ffp31 (i 0) ffw33)",
      "      (= (v34 val) (h.const nil) (facts (tag 7)))",
      "      (jump ffjn_11 v34))",
      "    (block ffcl_10 ()",
      "      (attrs cold)",
      "      (= (ffc35 val) (call.rt (sym rt_ffi_write_i32) p v12 v) (facts (tag 7)) (cap ffi))",
      "      (jump ffjn_11 ffc35))",
      "    (block ffjn_11 ((ffr_36 val))",
      "      (= (v37 val) (h.const (i 1)) (facts fix))",
      "      (ret v37)))"
    )
  );
}

/// `rd-i64` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_rdi64() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func rd-i64 ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (l_6 b1) (l.eq l_1 (i 0)))",
      "      (br l_6 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_7 b1) (l.gt l_0 (i 0)))",
      "      (br l_7 thn_5 orfx_20))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_8 val) (call.rt (sym rt_b_gt) p v6))",
      "      (= (l_9 i64) (l.val.bits l_8))",
      "      (= (l_10 b1) (l.ne l_9 (i 7)))",
      "      (br l_10 thn_5 orfx_20))",
      "    (block thn_5 ()",
      "      (= (v8 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm9 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc10 b1) (l.eq sbm9 (i 2)))",
      "      (br sbc10 ffcl_7 sbo_9))",
      "    (block sbo_9 ()",
      "      (= (fpw11 i64) (l.val.bits p))",
      "      (= (fpt12 i64) (l.and fpw11 (i 7)))",
      "      (= (fpf13 b1) (l.eq fpt12 (i 0)))",
      "      (br fpf13 ffp_10 ffcl_7))",
      "    (block ffp_10 ()",
      "      (= (fpp14 b1) (l.gt fpw11 (i 0)))",
      "      (br fpp14 ffo_11 ffcl_7))",
      "    (block ffo_11 ()",
      "      (= (ffb20 i64) (l.shr fpw11 (i 3)))",
      "      (= (ffp21 ptr) (l.i64.to.ptr ffb20) (cap ffi))",
      "      (= (ffv23 i64) (l.load (type i64) ffp21 (i 0)))",
      "      (= (ffh24 i64) (l.shl ffv23 (i 3)))",
      "      (= (ffk25 i64) (l.sar ffh24 (i 3)))",
      "      (= (ffq26 b1) (l.eq ffk25 ffv23))",
      "      (br ffq26 ffok_14 ffcl_7))",
      "    (block ffok_14 ()",
      "      (= (ffx27 val) (l.fix.word ffh24) (attr tag0 t))",
      "      (jump ffjn_8 ffx27))",
      "    (block ffcl_7 ()",
      "      (attrs cold)",
      "      (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
      "      (jump ffjn_8 ffc28))",
      "    (block ffjn_8 ((ffr_29 val))",
      "      (= (l_11 i64) (l.val.bits ffr_29))",
      "      (= (l_12 i64) (l.and l_11 (i 7)))",
      "      (= (mgk31 b1) (l.eq l_12 (i 0)))",
      "      (br mgk31 orok_18 orn_16))",
      "    (block orn_16 ()",
      "      (= (mgk33 b1) (l.eq l_12 (i 6)))",
      "      (br mgk33 orok_18 ortr_19))",
      "    (block ortr_19 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_18 ()",
      "      (ret ffr_29))",
      "    (block orfx_20 ()",
      "      (= (rfx38 val) (h.const (i -1)) (facts fix))",
      "      (ret rfx38)))"
    )
  );
}

/// `rd-u64be` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_rdu64be() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func rd-u64be ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (l_6 b1) (l.eq l_1 (i 0)))",
      "      (br l_6 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_7 b1) (l.gt l_0 (i 0)))",
      "      (br l_7 thn_5 orfx_20))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_8 val) (call.rt (sym rt_b_gt) p v6))",
      "      (= (l_9 i64) (l.val.bits l_8))",
      "      (= (l_10 b1) (l.ne l_9 (i 7)))",
      "      (br l_10 thn_5 orfx_20))",
      "    (block thn_5 ()",
      "      (= (v8 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm9 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc10 b1) (l.eq sbm9 (i 2)))",
      "      (br sbc10 ffcl_7 sbo_9))",
      "    (block sbo_9 ()",
      "      (= (fpw11 i64) (l.val.bits p))",
      "      (= (fpt12 i64) (l.and fpw11 (i 7)))",
      "      (= (fpf13 b1) (l.eq fpt12 (i 0)))",
      "      (br fpf13 ffp_10 ffcl_7))",
      "    (block ffp_10 ()",
      "      (= (fpp14 b1) (l.gt fpw11 (i 0)))",
      "      (br fpp14 ffo_11 ffcl_7))",
      "    (block ffo_11 ()",
      "      (= (ffb20 i64) (l.shr fpw11 (i 3)))",
      "      (= (ffp21 ptr) (l.i64.to.ptr ffb20) (cap ffi))",
      "      (= (ffv23 i64) (l.load (type i64) ffp21 (i 0)))",
      "      (= (ffbs24 i64) (l.bswap ffv23))",
      "      (= (ffq25 b1) (l.ult ffbs24 (i 1152921504606846976)))",
      "      (br ffq25 ffok_14 ffcl_7))",
      "    (block ffok_14 ()",
      "      (= (ffh26 i64) (l.shl ffbs24 (i 3)))",
      "      (= (ffx27 val) (l.fix.word ffh26) (attr tag0 t))",
      "      (jump ffjn_8 ffx27))",
      "    (block ffcl_7 ()",
      "      (attrs cold)",
      "      (= (ffc28 val) (call.rt (sym rt_ffi_read_u64_be) p v8) (cap ffi))",
      "      (jump ffjn_8 ffc28))",
      "    (block ffjn_8 ((ffr_29 val))",
      "      (= (l_11 i64) (l.val.bits ffr_29))",
      "      (= (l_12 i64) (l.and l_11 (i 7)))",
      "      (= (mgk31 b1) (l.eq l_12 (i 0)))",
      "      (br mgk31 orok_18 orn_16))",
      "    (block orn_16 ()",
      "      (= (mgk33 b1) (l.eq l_12 (i 6)))",
      "      (br mgk33 orok_18 ortr_19))",
      "    (block ortr_19 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_18 ()",
      "      (ret ffr_29))",
      "    (block orfx_20 ()",
      "      (= (rfx38 val) (h.const (i -1)) (facts fix))",
      "      (ret rfx38)))"
    )
  );
}

/// `div-s` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_divs() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func div-s ((a val) (b val)) -> (val)",
      "    (attrs (effects trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 0)))",
      "      (br l_2 lb_0 lb_1))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (trap (sym i64) a))",
      "    (block lb_0 ()",
      "      (= (l_3 i64) (l.val.bits b))",
      "      (= (l_4 i64) (l.and l_3 (i 7)))",
      "      (= (l_5 b1) (l.eq l_4 (i 0)))",
      "      (br l_5 body_0 lb_3))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym i64) b))",
      "    (block body_0 ()",
      "      (= (c5 b1) (l.eq l_3 (i 0)) (attr k1 \"fix\") (attr k0 \"fix\"))",
      "      (br c5 thn_0 els_1))",
      "    (block thn_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (ret v6))",
      "    (block els_1 ()",
      "      (= (l_9 b1) (l.ne l_3 (i 0)))",
      "      (br l_9 lb_4 lb_5))",
      "    (block lb_5 ()",
      "      (attrs cold)",
      "      (trap (sym div0)))",
      "    (block lb_4 ()",
      "      (= (l_10 i64) (l.sar l_0 (i 3)))",
      "      (= (l_11 i64) (l.sar l_3 (i 3)))",
      "      (= (l_12 i64) (l.sdiv l_10 l_11))",
      "      (= (l_13 i64) (l.mul l_12 l_11))",
      "      (= (l_14 i64) (l.sub l_10 l_13))",
      "      (= (l_15 i64) (l.sar l_3 (i 63)))",
      "      (= (l_16 i64) (l.xor l_14 l_15))",
      "      (= (l_17 i64) (l.sub l_16 l_15))",
      "      (= (l_18 i64) (l.sar l_17 (i 63)))",
      "      (= (l_19 i64) (l.add l_12 l_18))",
      "      (= (l_20 i64) (l.shl l_19 (i 3)))",
      "      (= (v7 val) (l.fix.word l_20) (attr tag0 t) (attr k1 \"fix\") (attr k0 \"fix\"))",
      "      (ret v7)))"
    )
  );
}

/// `div-u` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_divu() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func div-u ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_3 ()",
      "      (= (l_4 i64) (l.val.bits b))",
      "      (= (l_5 i64) (l.and l_4 (i 7)))",
      "      (= (mgk6 b1) (l.eq l_5 (i 0)))",
      "      (br mgk6 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk8 b1) (l.eq l_5 (i 6)))",
      "      (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (= (v12 val) (h.const (i 0)) (facts fix))",
      "      (= (l_10 b1) (l.eq l_5 (i 0)))",
      "      (br l_10 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_11 b1) (l.eq l_4 (i 0)))",
      "      (br l_11 thn_10 els_11))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_12 val) (call.rt (sym rt_b_num_eq) b v12))",
      "      (= (l_13 i64) (l.val.bits l_12))",
      "      (= (l_14 b1) (l.ne l_13 (i 7)))",
      "      (br l_14 thn_10 els_11))",
      "    (block thn_10 ()",
      "      (= (v14 val) (h.const (i 0)) (facts fix))",
      "      (ret v14))",
      "    (block els_11 ()",
      "      (= (l_16 i64) (l.val.bits a))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 0)))",
      "      (br l_18 lb_3 lb_4))",
      "    (block lb_3 ()",
      "      (= (l_19 i64) (l.sar l_16 (i 3)))",
      "      (jump lb_5 l_19))",
      "    (block lb_4 ()",
      "      (attrs cold)",
      "      (= (l_20 i64) (call.rt (sym rt_w1d_val_to_low_u64) a))",
      "      (jump lb_5 l_20))",
      "    (block lb_5 ((l_15 i64))",
      "      (= (l_22 i64) (l.val.bits b))",
      "      (= (l_23 i64) (l.and l_22 (i 7)))",
      "      (= (l_24 b1) (l.eq l_23 (i 0)))",
      "      (br l_24 lb_6 lb_7))",
      "    (block lb_6 ()",
      "      (= (l_25 i64) (l.sar l_22 (i 3)))",
      "      (jump lb_8 l_25))",
      "    (block lb_7 ()",
      "      (attrs cold)",
      "      (= (l_26 i64) (call.rt (sym rt_w1d_val_to_low_u64) b))",
      "      (jump lb_8 l_26))",
      "    (block lb_8 ((l_21 i64))",
      "      (= (l_27 b1) (l.ne l_21 (i 0)))",
      "      (br l_27 lb_10 lb_9))",
      "    (block lb_10 ()",
      "      (= (l_28 i64) (l.udiv l_15 l_21))",
      "      (= (r15 val) (call.rt (sym rt_w1d_u64_to_val) l_28))",
      "      (ret r15))",
      "    (block lb_9 ()",
      "      (attrs cold)",
      "      (trap (sym div0))))"
    )
  );
}

/// `f64-add` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_f64add() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-add ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_16 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_17 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_18 f64) (l.fadd l_16 l_17))",
      "      (= (l_19 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_19 (i 8) l_18)",
      "      (= (r4 val) (l.tag l_19 (i 5)) (facts (kind f64)))",
      "      (ret r4))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// `f64-lt` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_f64lt() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-lt ((a val) (b val)) -> (val)",
      "    (attrs (effects read trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_16 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_17 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_18 b1) (l.fcmp (sym olt) l_16 l_17))",
      "      (= (l_19 val) (h.const t))",
      "      (= (l_20 val) (h.const nil))",
      "      (= (r4 val) (l.select l_18 l_19 l_20))",
      "      (ret r4))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// `f64-max` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_f64max() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-max ((a val) (b val)) -> (val)",
      "    (attrs (effects read trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_16 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_17 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_18 b1) (l.fcmp (sym ogt) l_16 l_17))",
      "      (= (ic_s_0 val) (l.select l_18 a b))",
      "      (ret ic_s_0))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// `mix-4` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_mix4() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func mix-4 ((a val) (n val) (b val) (c val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
      "    (block entry ((a val) (n val) (b val) (c val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits n))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 0)))",
      "      (br l_10 lb_4 lb_5))",
      "    (block lb_5 ()",
      "      (attrs cold)",
      "      (trap (sym i64) n))",
      "    (block lb_4 ()",
      "      (= (l_11 i64) (l.val.bits b))",
      "      (= (l_12 i64) (l.and l_11 (i 7)))",
      "      (= (l_13 b1) (l.eq l_12 (i 5)))",
      "      (br l_13 lb_6 lb_3))",
      "    (block lb_6 ()",
      "      (= (l_14 val) (h.refine b (fact (tag 5))))",
      "      (= (l_15 i64) (l.load (type i64) l_14 (i -5)))",
      "      (= (l_16 i64) (l.and l_15 (i 248)))",
      "      (= (l_17 b1) (l.eq l_16 (i 216)))",
      "      (br l_17 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_19 i64) (l.val.bits c))",
      "      (= (c7 b1) (l.eq l_19 (i 7)))",
      "      (br c7 els_1 thn_0))",
      "    (block thn_0 ()",
      "      (= (l_21 i64) (l.sar l_8 (i 3)))",
      "      (= (l_22 f64) (l.cvt.f64.i64 l_21))",
      "      (= (l_23 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_24 f64) (l.fadd l_23 l_22))",
      "      (= (l_25 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_25 (i 8) l_24)",
      "      (= (r9 val) (l.tag l_25 (i 5)) (facts (kind f64)))",
      "      (ret r9))",
      "    (block els_1 ()",
      "      (ret b))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// `mix-ret-i64` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_mixreti64() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func mix-ret-i64 ((a val) (b val) (n val)) -> (val)",
      "    (attrs (effects read trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val) (n val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 lb_6 lb_3))",
      "    (block lb_6 ()",
      "      (= (l_16 i64) (l.val.bits n))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 0)))",
      "      (br l_18 body_0 lb_8))",
      "    (block lb_8 ()",
      "      (attrs cold)",
      "      (trap (sym i64) n))",
      "    (block body_0 ()",
      "      (= (l_19 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_20 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_21 b1) (l.fcmp (sym olt) l_19 l_20))",
      "      (= (l_26 i64) (l.add l_16 (i 8)))",
      "      (= (v9 val) (l.fix.word l_26) (attr tag0 t))",
      "      (= (ic_s_0 val) (l.select l_21 n v9))",
      "      (ret ic_s_0))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// `s3` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_s3() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func s3 ((x val)) -> (val)",
      "    (attrs loop-opt)",
      "    (block entry ((x val))",
      "      (= (l_0 i64) (l.val.bits x))",
      "      (= (v2 val) (h.const (i 0)) (facts fix))",
      "      (= (v1 val) (h.const (i 1)) (facts fix))",
      "      (= (c0 b1) (l.eq l_0 (i 7)))",
      "      (= (ic_s_0 val) (l.select c0 v2 v1) (facts fix))",
      "      (ret ic_s_0)))"
    )
  );
}

/// `noop-alloc` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_noop() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func noop-alloc ((x val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((x val))",
      "      (= (l_0 i64) (l.val.bits x))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const nil) (facts (tag 7)))",
      "      (= (l_4 ptr) (l.alloc (i 24) (i 6152)))",
      "      (l.store (type val) l_4 (i 8) x)",
      "      (l.store (type val) l_4 (i 16) v6)",
      "      (= (v7 val) (l.tag l_4 (i 1)) (facts (kind pair)))",
      "      (= (r8 val) (call.rt (sym rt_b_len) v7) (facts fix))",
      "      (ret r8)))"
    )
  );
}

/// `div-g` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_divg() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func div-g ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_3 ()",
      "      (= (l_4 i64) (l.val.bits b))",
      "      (= (l_5 i64) (l.and l_4 (i 7)))",
      "      (= (mgk6 b1) (l.eq l_5 (i 0)))",
      "      (br mgk6 orok_8 orn_6))",
      "    (block orn_6 ()",
      "      (= (mgk8 b1) (l.eq l_5 (i 6)))",
      "      (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block orok_8 ()",
      "      (= (v12 val) (h.const (i 0)) (facts fix))",
      "      (= (l_10 b1) (l.eq l_5 (i 0)))",
      "      (br l_10 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_11 b1) (l.eq l_4 (i 0)))",
      "      (br l_11 thn_10 els_11))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_12 val) (call.rt (sym rt_b_num_eq) b v12))",
      "      (= (l_13 i64) (l.val.bits l_12))",
      "      (= (l_14 b1) (l.ne l_13 (i 7)))",
      "      (br l_14 thn_10 els_11))",
      "    (block thn_10 ()",
      "      (= (v14 val) (h.const (i 0)) (facts fix))",
      "      (ret v14))",
      "    (block els_11 ()",
      "      (= (l_16 i64) (l.val.bits a))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 0)))",
      "      (br l_18 lb_3 lb_4))",
      "    (block lb_3 ()",
      "      (= (l_19 i64) (l.sar l_16 (i 3)))",
      "      (jump lb_5 l_19))",
      "    (block lb_4 ()",
      "      (attrs cold)",
      "      (= (l_20 i64) (call.rt (sym rt_w1d_val_to_low_u64) a))",
      "      (jump lb_5 l_20))",
      "    (block lb_5 ((l_15 i64))",
      "      (= (l_22 i64) (l.val.bits b))",
      "      (= (l_23 i64) (l.and l_22 (i 7)))",
      "      (= (l_24 b1) (l.eq l_23 (i 0)))",
      "      (br l_24 lb_6 lb_7))",
      "    (block lb_6 ()",
      "      (= (l_25 i64) (l.sar l_22 (i 3)))",
      "      (jump lb_8 l_25))",
      "    (block lb_7 ()",
      "      (attrs cold)",
      "      (= (l_26 i64) (call.rt (sym rt_w1d_val_to_low_u64) b))",
      "      (jump lb_8 l_26))",
      "    (block lb_8 ((l_21 i64))",
      "      (= (l_27 b1) (l.ne l_21 (i 0)))",
      "      (br l_27 lb_10 lb_9))",
      "    (block lb_10 ()",
      "      (= (l_28 i64) (l.udiv l_15 l_21))",
      "      (= (r15 val) (call.rt (sym rt_w1d_u64_to_val) l_28))",
      "      (ret r15))",
      "    (block lb_9 ()",
      "      (attrs cold)",
      "      (trap (sym div0))))"
    )
  );
}

/// `rd-i64-fx` from the `-O2` dump of its kernel source.
[[nodiscard]] AlVal xa_be_leaf_fx_rdi64fx() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func rd-i64-fx ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (l_6 b1) (l.eq l_1 (i 0)))",
      "      (br l_6 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_7 b1) (l.gt l_0 (i 0)))",
      "      (br l_7 thn_5 els_6))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      "      (= (l_8 val) (call.rt (sym rt_b_gt) p v6))",
      "      (= (l_9 i64) (l.val.bits l_8))",
      "      (= (l_10 b1) (l.ne l_9 (i 7)))",
      "      (br l_10 thn_5 els_6))",
      "    (block thn_5 ()",
      "      (= (v8 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm9 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc10 b1) (l.eq sbm9 (i 2)))",
      "      (br sbc10 ffcl_7 sbo_9))",
      "    (block sbo_9 ()",
      "      (= (fpw11 i64) (l.val.bits p))",
      "      (= (fpt12 i64) (l.and fpw11 (i 7)))",
      "      (= (fpf13 b1) (l.eq fpt12 (i 0)))",
      "      (br fpf13 ffp_10 ffcl_7))",
      "    (block ffp_10 ()",
      "      (= (fpp14 b1) (l.gt fpw11 (i 0)))",
      "      (br fpp14 ffo_11 ffcl_7))",
      "    (block ffo_11 ()",
      "      (= (ffb20 i64) (l.shr fpw11 (i 3)))",
      "      (= (ffp21 ptr) (l.i64.to.ptr ffb20) (cap ffi))",
      "      (= (ffv23 i64) (l.load (type i64) ffp21 (i 0)))",
      "      (= (ffh24 i64) (l.shl ffv23 (i 3)))",
      "      (= (ffk25 i64) (l.sar ffh24 (i 3)))",
      "      (= (ffq26 b1) (l.eq ffk25 ffv23))",
      "      (br ffq26 ffok_14 ffcl_7))",
      "    (block ffok_14 ()",
      "      (= (ffx27 val) (l.fix.word ffh24) (attr tag0 t))",
      "      (jump ffjn_8 ffx27))",
      "    (block ffcl_7 ()",
      "      (attrs cold)",
      "      (= (ffc28 val) (call.rt (sym rt_ffi_read_i64_fx) p v8) (facts fix) (cap ffi))",
      "      (jump ffjn_8 ffc28))",
      "    (block ffjn_8 ((ffr_29 val))",
      "      (ret ffr_29))",
      "    (block els_6 ()",
      "      (= (v30 val) (h.const (i -1)) (facts fix))",
      "      (ret v30)))"
    )
  );
}

