// [Alien pure view (cpp) | 16 fns, 2 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
}
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
}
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }

namespace acr_huff {

// export: hufftable, make-hufftable, hufftable-codes, hufftable-lens, hufftable-left, hufftable-right, hufftable-syms, acr-huff-build-table, acr-huff-encode-with, acr-huff-encode, acr-huff-decode-range-with, acr-huff-decode-limit, acr-huff-decode

// namespace res = result  (import result)

/// Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie.
struct HuffTable {
  std::vector<int64_t> codes;
  std::vector<int64_t> lens;
  std::vector<int64_t> left;
  std::vector<int64_t> right;
  std::vector<int64_t> syms;
};

[[nodiscard]] inline HuffTable make_hufftable(std::vector<int64_t> codes, std::vector<int64_t> lens, std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms) {
  return HuffTable{std::move(codes), std::move(lens), std::move(left), std::move(right), std::move(syms)};
}

/// Mutable-style accumulator record passed while building the 520-node Huffman decode trie.
struct HuffTrieAcc {
  std::vector<int64_t> left;
  std::vector<int64_t> right;
  std::vector<int64_t> syms;
  int64_t alloc;
};

[[nodiscard]] inline HuffTrieAcc make_hufftrieacc(std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t alloc) {
  return HuffTrieAcc{std::move(left), std::move(right), std::move(syms), std::move(alloc)};
}

/// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
// local
[[nodiscard]] std::vector<int64_t> huff_bitlens_vec() {
  return std::vector<int64_t>{
    int64_t{13},
    int64_t{23},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{24},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{30},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{28},
    int64_t{6},
    int64_t{10},
    int64_t{10},
    int64_t{12},
    int64_t{13},
    int64_t{6},
    int64_t{8},
    int64_t{11},
    int64_t{10},
    int64_t{10},
    int64_t{8},
    int64_t{11},
    int64_t{8},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{5},
    int64_t{5},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{15},
    int64_t{6},
    int64_t{12},
    int64_t{10},
    int64_t{13},
    int64_t{6},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{8},
    int64_t{7},
    int64_t{8},
    int64_t{13},
    int64_t{19},
    int64_t{13},
    int64_t{14},
    int64_t{6},
    int64_t{15},
    int64_t{5},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{7},
    int64_t{7},
    int64_t{6},
    int64_t{6},
    int64_t{6},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{6},
    int64_t{5},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{7},
    int64_t{15},
    int64_t{11},
    int64_t{14},
    int64_t{13},
    int64_t{28},
    int64_t{20},
    int64_t{22},
    int64_t{20},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{24},
    int64_t{23},
    int64_t{24},
    int64_t{24},
    int64_t{22},
    int64_t{23},
    int64_t{24},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{24},
    int64_t{22},
    int64_t{21},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{24},
    int64_t{21},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{21},
    int64_t{21},
    int64_t{22},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{23},
    int64_t{23},
    int64_t{20},
    int64_t{22},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{23},
    int64_t{26},
    int64_t{26},
    int64_t{20},
    int64_t{19},
    int64_t{22},
    int64_t{23},
    int64_t{22},
    int64_t{25},
    int64_t{26},
    int64_t{26},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{24},
    int64_t{25},
    int64_t{19},
    int64_t{21},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{27},
    int64_t{24},
    int64_t{21},
    int64_t{21},
    int64_t{26},
    int64_t{26},
    int64_t{28},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{20},
    int64_t{24},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{21},
    int64_t{21},
    int64_t{23},
    int64_t{22},
    int64_t{22},
    int64_t{25},
    int64_t{25},
    int64_t{24},
    int64_t{24},
    int64_t{26},
    int64_t{23},
    int64_t{26},
    int64_t{27},
    int64_t{26},
    int64_t{26},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{28},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{27},
    int64_t{26},
    int64_t{30},
  };
}

/// Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
// local
[[nodiscard]] int64_t swap_u32(int64_t w) {
  return ((al_shl((w & int64_t{255}), int64_t{24}) | al_shl((al_shr(w, int64_t{8}) & int64_t{255}), int64_t{16})) | (al_shl((al_shr(w, int64_t{16}) & int64_t{255}), int64_t{8}) | (al_shr(w, int64_t{24}) & int64_t{255})));
}

/// Encode an unsigned 32-bit word as 4 big-endian bytes.
// local
[[nodiscard]] std::string u32_be(int64_t w) {
  return al_bytes_u32(swap_u32(w));
}

/// Count how many Huffman symbols occupy each bit length 1..30.
// local
[[nodiscard]] std::vector<int64_t> huff_count_lens(std::vector<int64_t> lens, int64_t i, std::vector<int64_t> counts) {
  if (i >= int64_t{257}) {
    return counts;
  } else {
    const auto bl = al_at(lens, i);
    const auto c1 = al_vec_set(counts, bl, al_fx_add(al_vec_ref(counts, bl), int64_t{1}));
    return huff_count_lens(lens, al_fx_add(i, int64_t{1}), c1);
  }
}

/// Compute the starting canonical Huffman codeword for each bit length 1..30.
// local
[[nodiscard]] std::vector<int64_t> huff_next_codes(std::vector<int64_t> counts, int64_t bl, int64_t code, std::vector<int64_t> next_c) {
  if (bl > int64_t{30}) {
    return next_c;
  } else {
    const auto nc = al_shl(al_fx_add(code, al_vec_ref(counts, al_fx_sub(bl, int64_t{1}))), int64_t{1});
    const auto next_c1 = al_vec_set(next_c, bl, nc);
    return huff_next_codes(counts, al_fx_add(bl, int64_t{1}), nc, next_c1);
  }
}

/// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
// local
[[nodiscard]] std::vector<int64_t> huff_assign_codes(std::vector<int64_t> lens, std::vector<int64_t> next_c, int64_t i, std::vector<int64_t> codes) {
  if (i >= int64_t{257}) {
    return codes;
  } else {
    const auto bl = al_at(lens, i);
    const auto c = al_vec_ref(next_c, bl);
    const auto codes1 = al_vec_set(codes, i, c);
    const auto next_c1 = al_vec_set(next_c, bl, al_fx_add(c, int64_t{1}));
    return huff_assign_codes(lens, next_c1, al_fx_add(i, int64_t{1}), codes1);
  }
}

/// Insert one symbol codeword into the binary Huffman decode trie.
// local
[[nodiscard]] HuffTrieAcc huff_trie_insert_bits(std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t node, int64_t code, int64_t bit_idx, int64_t sym, int64_t alloc) {
  if (bit_idx < int64_t{0}) {
    return make_hufftrieacc(left, right, al_vec_set(syms, node, sym), alloc);
  } else {
    const auto b = (al_shr(code, bit_idx) & int64_t{1});
    const auto child = al_if((b == int64_t{0}), [&]() { return al_vec_ref(left, node); }, [&]() { return al_vec_ref(right, node); });
    if (child >= int64_t{0}) {
      return huff_trie_insert_bits(
        left,
        right,
        syms,
        child,
        code,
        al_fx_sub(bit_idx, int64_t{1}),
        sym,
        alloc
      );
    } else {
      const auto nn = alloc;
      if (b == int64_t{0}) {
        return huff_trie_insert_bits(
          al_vec_set(left, node, nn),
          right,
          syms,
          nn,
          code,
          al_fx_sub(bit_idx, int64_t{1}),
          sym,
          al_fx_add(alloc, int64_t{1})
        );
      } else {
        return huff_trie_insert_bits(
          left,
          al_vec_set(right, node, nn),
          syms,
          nn,
          code,
          al_fx_sub(bit_idx, int64_t{1}),
          sym,
          al_fx_add(alloc, int64_t{1})
        );
      }
    }
  }
}

/// Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols.
// local
[[nodiscard]] HuffTrieAcc huff_trie_build(std::vector<int64_t> codes, std::vector<int64_t> lens, std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t i, int64_t alloc) {
  if (i >= int64_t{257}) {
    return make_hufftrieacc(left, right, syms, alloc);
  } else {
    const auto acc1 = huff_trie_insert_bits(
      left,
      right,
      syms,
      int64_t{0},
      al_vec_ref(codes, i),
      al_fx_sub(al_at(lens, i), int64_t{1}),
      i,
      alloc
    );
    return huff_trie_build(
      codes,
      lens,
      acc1.left,
      acc1.right,
      acc1.syms,
      al_fx_add(i, int64_t{1}),
      acc1.alloc
    );
  }
}

/// Build the complete RFC 7541 Appendix B Huffman encode/decode table.
[[nodiscard]] HuffTable acr_huff_build_table() {
  const auto lens = huff_bitlens_vec();
  const auto counts = huff_count_lens(lens, int64_t{0}, al_i64_vec_make(int64_t{32}, int64_t{0}));
  const auto next_c = huff_next_codes(
    counts,
    int64_t{1},
    int64_t{0},
    al_i64_vec_make(int64_t{32}, int64_t{0})
  );
  const auto codes = huff_assign_codes(lens, next_c, int64_t{0}, al_i64_vec_make(int64_t{257}, int64_t{0}));
  const auto tacc = huff_trie_build(
    codes,
    lens,
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    al_i64_vec_make(int64_t{520}, int64_t{-1}),
    int64_t{0},
    int64_t{1}
  );
  return make_hufftable(codes, lens, tacc.left, tacc.right, tacc.syms);
}

/// Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
/// Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
// local
// !unique: sb: !strbuf
[[nodiscard]] std::string huff_encode_loop(std::string s, int64_t i, int64_t n, std::vector<int64_t> codes, std::vector<int64_t> lens, int64_t acc, int64_t nbits, Strbuf sb) {
  if (nbits >= int64_t{8}) {
    const auto rem = al_fx_sub(nbits, int64_t{8});
    const auto oct = (al_shr(acc, rem) & int64_t{255});
    const auto acc1 = al_if((rem == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (acc & al_fx_sub(al_shl(int64_t{1}, rem), int64_t{1})); });
    return huff_encode_loop(s, i, n, codes, lens, acc1, rem, strbuf_push_byte_bang(sb, oct));
  } else if (i >= n) {
    if (nbits == int64_t{0}) {
      return strbuf_to_str(sb);
    } else {
      const auto pad = al_fx_sub(int64_t{8}, nbits);
      const auto oct = (al_shl(acc, pad) | al_fx_sub(al_shl(int64_t{1}, pad), int64_t{1}));
      return strbuf_to_str(strbuf_push_byte_bang(sb, (oct & int64_t{255})));
    }
  } else {
    const auto b = al_at(s, i);
    const auto bl = al_at(lens, b);
    if ((bl < int64_t{1}) || (bl > int64_t{30})) {
      return "";
    } else {
      const auto acc1 = (al_shl(acc, bl) | al_vec_ref(codes, b));
      const auto nb1 = al_fx_add(nbits, bl);
      return huff_encode_loop(s, al_fx_add(i, int64_t{1}), n, codes, lens, acc1, nb1, sb);
    }
  }
}

/// Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table).
[[nodiscard]] std::string acr_huff_encode_with(HuffTable ht, std::string s) {
  const auto codes = ht.codes;
  const auto lens = ht.lens;
  if ((al_len(codes) < int64_t{256}) || (al_len(lens) < int64_t{256})) {
    return "";
  } else {
    return huff_encode_loop(
      s,
      int64_t{0},
      al_len(s),
      codes,
      lens,
      int64_t{0},
      int64_t{0},
      strbuf_new(al_len(s))
    );
  }
}

/// Encode s using RFC 7541 Appendix B Huffman coding.
[[nodiscard]] std::string acr_huff_encode(std::string s) {
  return acr_huff_encode_with(acr_huff_build_table(), s);
}

/// Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte.
// local
// !unique: sb: !strbuf
[[nodiscard]] res::Result<std::string, std::string> huff_decode_loop(std::string s, int64_t i, int64_t end, int64_t oct, int64_t bit_idx, int64_t node, int64_t bits_in_sym, bool all_ones, std::vector<int64_t> left, std::vector<int64_t> right, std::vector<int64_t> syms, int64_t tlen, Strbuf sb, int64_t count, int64_t limit) {
  if (bit_idx < int64_t{0}) {
    if (i >= end) {
      if ((bits_in_sym <= int64_t{7}) && ((bits_in_sym == int64_t{0}) || all_ones)) {
        return res::ok(strbuf_to_str(sb));
      } else {
        return res::err("huff: invalid RFC 7541 padding");
      }
    } else {
      return huff_decode_loop(
        s,
        al_fx_add(i, int64_t{1}),
        end,
        al_at(s, i),
        int64_t{7},
        node,
        bits_in_sym,
        all_ones,
        left,
        right,
        syms,
        tlen,
        sb,
        count,
        limit
      );
    }
  } else {
    const auto b = (al_shr(oct, bit_idx) & int64_t{1});
    const auto next = al_if((b == int64_t{0}), [&]() { return al_vec_ref(left, node); }, [&]() { return al_vec_ref(right, node); });
    const auto bit1 = al_fx_sub(bit_idx, int64_t{1});
    if ((next < int64_t{0}) || (next >= tlen)) {
      return res::err("huff: invalid codeword");
    } else {
      const auto symbol = al_vec_ref(syms, next);
      if (symbol == int64_t{256}) {
        return res::err("huff: unexpected EOS symbol");
      } else if (symbol < int64_t{0}) {
        return huff_decode_loop(
          s,
          i,
          end,
          oct,
          bit1,
          next,
          al_fx_add(bits_in_sym, int64_t{1}),
          (all_ones && (b == int64_t{1})),
          left,
          right,
          syms,
          tlen,
          sb,
          count,
          limit
        );
      } else if (symbol > int64_t{255}) {
        return res::err("huff: invalid Huffman table");
      } else if (count >= limit) {
        return res::err("huff: decoded length exceeds budget");
      } else {
        return huff_decode_loop(
          s,
          i,
          end,
          oct,
          bit1,
          int64_t{0},
          int64_t{0},
          true,
          left,
          right,
          syms,
          tlen,
          strbuf_push_byte_bang(sb, symbol),
          al_fx_add(count, int64_t{1}),
          limit
        );
      }
    }
  }
}

/// Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit.
[[nodiscard]] res::Result<std::string, std::string> acr_huff_decode_range_with(HuffTable ht, std::string s, int64_t start, int64_t end, int64_t limit) {
  const auto left = ht.left;
  const auto right = ht.right;
  const auto syms = ht.syms;
  const auto tlen = al_len(left);
  if ((start < int64_t{0}) || (end < start) || (end > al_len(s))) {
    return res::err("huff: invalid slice bounds");
  } else if (limit < int64_t{0}) {
    return res::err("huff: negative limit");
  } else if ((tlen <= int64_t{0}) || (!(al_len(right) == tlen)) || (!(al_len(syms) == tlen))) {
    return res::err("huff: invalid Huffman table");
  } else {
    const auto eff_lim = ((limit > int64_t{67108864}) ? int64_t{67108864} : limit);
    const auto raw_len = al_fx_sub(end, start);
    const auto init_cap = al_if((raw_len < eff_lim), [&]() { return raw_len; }, [&]() { return eff_lim; });
    return huff_decode_loop(
      s,
      start,
      end,
      int64_t{0},
      int64_t{-1},
      int64_t{0},
      int64_t{0},
      true,
      left,
      right,
      syms,
      tlen,
      strbuf_new(init_cap),
      int64_t{0},
      eff_lim
    );
  }
}

/// Decode a Huffman-encoded string with an explicit decoded-byte budget limit.
[[nodiscard]] res::Result<std::string, std::string> acr_huff_decode_limit(std::string s, int64_t limit) {
  return acr_huff_decode_range_with(acr_huff_build_table(), s, int64_t{0}, al_len(s), limit);
}

/// Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB).
[[nodiscard]] std::optional<std::string> acr_huff_decode(std::string s) {
  const auto n = al_len(s);
  const auto max_out = al_fx_div(al_fx_add(al_fx_mul(n, int64_t{8}), int64_t{4}), int64_t{5});
  const auto cap = al_if((max_out > int64_t{67108864}), [&]() { return int64_t{67108864}; }, [&]() { return max_out; });
  (void)(acr_huff_decode_limit(s, cap));
  if (false) {
    return v;
  }
  if (false) {
    return std::nullopt;
  }
  return std::nullopt;
}

}  // namespace acr_huff

