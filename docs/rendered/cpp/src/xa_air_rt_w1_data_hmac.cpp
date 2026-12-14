// [Alien pure view (cpp) | 16 fns, 0 structs | 0 effectful]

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

/// Static error strings for invalid midstate/block arguments passed to HMAC-SHA256 and SHA-256 midstate builtins.
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_data() {
  return sexp(
    sexp(
      al_sym("data"),
      "rt_d_hmac_sha256_bad_st",
      "string",
      "bytes-hmac-sha256-mac: state must be 64 bytes\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_sha256_mid_bad_blk",
      "string",
      "bytes-sha256-midstate: input length must be a positive multiple of 64\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_sha256_mid_bad_arg",
      "string",
      "bytes-sha256-from-midstate: invalid state, prefix, or output length\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_sha256_slice_bad_arg",
      "string",
      "bytes-sha256-slice: invalid offset, length, or total size\n"
    )
  );
}

/// Precompute 64-byte opaque HMAC-SHA256 midstate `ipad_st[32] || opad_st[32]` into `out_obj + 16`, wiping scratch.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_init_raw_routine() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hmac_sha256_init_raw",
      sexp(
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("klen"), al_sym("i64")),
        sexp(al_sym("out_obj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("scratch"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(
            al_sym("opad"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{64})
          ),
          sexp(
            al_sym("shani"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("klen"), int64_t{32}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("kptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
              sexp(
                al_sym("k0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{0})
              ),
              sexp(
                al_sym("k1"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{8})
              ),
              sexp(
                al_sym("k2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{16})
              ),
              sexp(
                al_sym("k3"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{24})
              ),
              sexp(
                al_sym("hcp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
                )
              ),
              sexp(
                al_sym("ip16"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("hcp"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("op16"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("hcp"),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{0},
              sexp(al_sym("xor"), al_sym("k0"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{8},
              sexp(al_sym("xor"), al_sym("k1"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{16},
              sexp(al_sym("xor"), al_sym("k2"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{24},
              sexp(al_sym("xor"), al_sym("k3"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("scratch"),
              int64_t{32},
              al_sym("ip16")
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("scratch"),
              int64_t{48},
              al_sym("ip16")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{64},
              sexp(al_sym("xor"), al_sym("k0"), int64_t{6655295901103053916LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{72},
              sexp(al_sym("xor"), al_sym("k1"), int64_t{6655295901103053916LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{80},
              sexp(al_sym("xor"), al_sym("k2"), int64_t{6655295901103053916LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{88},
              sexp(al_sym("xor"), al_sym("k3"), int64_t{6655295901103053916LL})
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("scratch"),
              int64_t{96},
              al_sym("op16")
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("scratch"),
              int64_t{112},
              al_sym("op16")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("klen"), int64_t{64}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_sha256_raw",
                al_sym("kp"),
                al_sym("klen"),
                sexp(al_sym("ptr->i64"), al_sym("scratch"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("k0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{0})
                  ),
                  sexp(
                    al_sym("k1"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{8})
                  ),
                  sexp(
                    al_sym("k2"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{16})
                  ),
                  sexp(
                    al_sym("k3"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{24})
                  ),
                  sexp(
                    al_sym("hcp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
                    )
                  ),
                  sexp(
                    al_sym("ip16"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("hcp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("op16"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("hcp"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{0},
                  sexp(al_sym("xor"), al_sym("k0"), int64_t{3906369333256140342LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{8},
                  sexp(al_sym("xor"), al_sym("k1"), int64_t{3906369333256140342LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{16},
                  sexp(al_sym("xor"), al_sym("k2"), int64_t{3906369333256140342LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{24},
                  sexp(al_sym("xor"), al_sym("k3"), int64_t{3906369333256140342LL})
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("scratch"),
                  int64_t{32},
                  al_sym("ip16")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("scratch"),
                  int64_t{48},
                  al_sym("ip16")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{64},
                  sexp(al_sym("xor"), al_sym("k0"), int64_t{6655295901103053916LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{72},
                  sexp(al_sym("xor"), al_sym("k1"), int64_t{6655295901103053916LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{80},
                  sexp(al_sym("xor"), al_sym("k2"), int64_t{6655295901103053916LL})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  int64_t{88},
                  sexp(al_sym("xor"), al_sym("k3"), int64_t{6655295901103053916LL})
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("scratch"),
                  int64_t{96},
                  al_sym("op16")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("scratch"),
                  int64_t{112},
                  al_sym("op16")
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("kptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{8}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{16}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{24}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{32}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{40}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{48}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("scratch"), int64_t{56}, int64_t{0}),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("klen")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("scratch"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("klen")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("scratch"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("kptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{8}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("kw"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          al_sym("scratch"),
                          al_sym("j"),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("scratch"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0},
                      sexp(al_sym("xor"), al_sym("kw"), int64_t{3906369333256140342LL})
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("opad"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0},
                      sexp(al_sym("xor"), al_sym("kw"), int64_t{6655295901103053916LL})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("h0p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")))
            ),
            sexp(
              al_sym("h0a"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("h0p"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("h0b"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("h0p"),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out_obj"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("op"),
            int64_t{0},
            al_sym("h0a")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("op"),
            int64_t{16},
            al_sym("h0b")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("op"),
            int64_t{32},
            al_sym("h0a")
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("op"),
            int64_t{48},
            al_sym("h0b")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                al_sym("op"),
                sexp(al_sym("ptr->i64"), al_sym("scratch")),
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                sexp(al_sym("ptr+"), al_sym("op"), int64_t{32}),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{64}),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                al_sym("op"),
                sexp(al_sym("ptr->i64"), al_sym("scratch")),
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                sexp(al_sym("ptr+"), al_sym("op"), int64_t{32}),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{64}),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scratch"))),
            sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("wi"), int64_t{128}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("wi"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
          )
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("out_obj"), int64_t{2}))
        )
      )
    )
  );
}

/// Frameless tailcall entrypoint `bytes-hmac-sha256-init(key) -> str(64)` plus GC-safe slow/sandbox helper.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_init_builtin() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hmac_sha256_init_slow",
      sexp(sexp(al_sym("key"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("klen0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2})
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("kcost"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(al_sym(">"), al_sym("klen0"), int64_t{64}),
                al_sym("klen0"),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{2}, sexp(al_sym("shr"), al_sym("kcost"), int64_t{6}))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{64})),
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2})
          ),
          sexp(
            al_sym("klen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ok")), int64_t{8})
          ),
          sexp(
            al_sym("oo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hmac_sha256_init_raw",
          sexp(al_sym("+"), al_sym("ok"), int64_t{16}),
          al_sym("klen"),
          al_sym("oo")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_hmac_sha256_init",
      sexp(sexp(al_sym("key"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{88}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(al_sym("u<"), al_sym("nxt"), al_sym("hp0")),
              sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
            ),
            sexp(al_sym("tailcall"), "rt_w1d_hmac_sha256_init_slow", al_sym("key"))
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
              sexp(al_sym("ok"), al_sym("i64"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ok")), int64_t{8})
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{22544}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{64}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{80}, int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_hmac_sha256_init_raw",
              sexp(al_sym("+"), al_sym("ok"), int64_t{16}),
              al_sym("klen"),
              al_sym("hp0")
            )
          )
        )
      )
    )
  );
}

/// Compute 32-byte HMAC-SHA256 tag from precomputed 64-byte midstate `stp` into `out_obj + 16`, wiping scratch.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_mac_raw_routine() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hmac_sha256_mac_raw",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64")),
        sexp(al_sym("out_obj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("scratch"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{160})),
          sexp(
            al_sym("mblk"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{32})
          ),
          sexp(al_sym("sptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp"))),
          sexp(
            al_sym("shani"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0}
            )
          ),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{0},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("sptr"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{16},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("sptr"),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("mlen"), int64_t{64}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nblks"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{6}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                al_sym("scratch"),
                al_sym("mp"),
                al_sym("nblks")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                al_sym("scratch"),
                al_sym("mp"),
                al_sym("nblks")
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("shl"), al_sym("nblks"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlen"), al_sym("pos"))),
            sexp(
              al_sym("mptr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("mp"), al_sym("pos")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("rem"), int64_t{56}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{16})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{24})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{32})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{40},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{40})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{48},
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), int64_t{48})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{56}, int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{56})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("mblk"),
                    al_sym("i"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("mblk"),
                al_sym("rem"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{64}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{72}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{80}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{88}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{96}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{104}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{112}, int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{120},
                sexp(
                  al_sym("bswap64"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{64}, al_sym("mlen")), int64_t{3})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_sha256_blocks_shani",
                  al_sym("scratch"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                  int64_t{2}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sha256_blocks_scalar",
                  al_sym("scratch"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                  int64_t{2}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("rem")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mblk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("z"), int64_t{56}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), al_sym("z"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("mblk"),
                al_sym("rem"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                int64_t{56},
                sexp(
                  al_sym("bswap64"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{64}, al_sym("mlen")), int64_t{3})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_sha256_blocks_shani",
                  al_sym("scratch"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                  int64_t{1}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sha256_blocks_scalar",
                  al_sym("scratch"),
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{32},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{36},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{4})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{40},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{8})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{44},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{12})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{48},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{16})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{52},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{20})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{56},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{24})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("scratch"),
          int64_t{60},
          sexp(
            al_sym("bswap32"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{28})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hcp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
              )
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("scratch"),
            int64_t{64},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("hcp"),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("vstore"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("scratch"),
            int64_t{80},
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("hcp"),
              int64_t{48}
            )
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{0},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("sptr"),
            int64_t{32}
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{16},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("sptr"),
            int64_t{48}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_sha256_blocks_shani",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out_obj"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{0},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{4},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{4})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{8},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{8})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{12},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{12})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{16},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{16})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{20},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{20})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{24},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{24})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{28},
            sexp(
              al_sym("bswap32"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{28})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scratch"))),
            sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("wi"), int64_t{160}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("wi"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
          )
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("out_obj"), int64_t{2}))
        )
      )
    )
  );
}

/// Frameless tailcall entrypoint `bytes-hmac-sha256-mac(state64, msg) -> str(32)` plus error and GC-safe slow helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_mac_builtin() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hmac_sha256_bad_st",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_hmac_sha256_bad_st")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hmac_sha256_mac_slow",
      sexp(sexp(al_sym("state64"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("+"),
            int64_t{2},
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
                ),
                int64_t{8}
              ),
              int64_t{6}
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{32})),
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("state64")), int64_t{2})
          ),
          sexp(
            al_sym("om"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
          ),
          sexp(
            al_sym("mlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om")), int64_t{8})
          ),
          sexp(
            al_sym("oo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hmac_sha256_mac_raw",
          sexp(al_sym("+"), al_sym("os"), int64_t{16}),
          sexp(al_sym("+"), al_sym("om"), int64_t{16}),
          al_sym("mlen"),
          al_sym("oo")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_hmac_sha256_mac",
      sexp(sexp(al_sym("state64"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("state64"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("os0"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
            sexp(al_sym("om0"), al_sym("i64"), sexp(al_sym("-"), al_sym("wm"), int64_t{2}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os0")), int64_t{8}),
              int64_t{64}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_hmac_sha256_bad_st")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{56}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("hp0")),
                sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_hmac_sha256_mac_slow",
                al_sym("state64"),
                al_sym("msg")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
                sexp(
                  al_sym("mlen0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om0")), int64_t{8})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{14352}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{32}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{48}, int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_hmac_sha256_mac_raw",
                sexp(al_sym("+"), al_sym("os0"), int64_t{16}),
                sexp(al_sym("+"), al_sym("om0"), int64_t{16}),
                al_sym("mlen0"),
                al_sym("hp0")
              )
            )
          )
        )
      )
    )
  );
}

/// Compress `nblks` 64-byte blocks starting from SHA-256 IV into raw 32-byte midstate `out_obj + 16`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sha256_midstate_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_mid_bad_blk",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_sha256_mid_bad_blk")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_midstate_raw",
      sexp(
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("nblks"), al_sym("i64")),
        sexp(al_sym("out_obj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h0p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")))
          ),
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out_obj"), int64_t{16}))
          ),
          sexp(
            al_sym("shani"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("op"),
          int64_t{0},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("h0p"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("op"),
          int64_t{16},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("h0p"),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_sha256_blocks_shani",
            al_sym("op"),
            al_sym("bp"),
            al_sym("nblks")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            al_sym("op"),
            al_sym("bp"),
            al_sym("nblks")
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("out_obj"), int64_t{2}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_midstate_slow",
      sexp(sexp(al_sym("blk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("blk")), int64_t{2})
              ),
              int64_t{8}
            ),
            int64_t{6}
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{32})),
          sexp(
            al_sym("ob"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("blk")), int64_t{2})
          ),
          sexp(
            al_sym("nblks"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8}),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("oo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_sha256_midstate_raw",
          sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
          al_sym("nblks"),
          al_sym("oo")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_sha256_midstate",
      sexp(sexp(al_sym("blk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("blk")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("blen"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("blen"), int64_t{63}), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_sha256_mid_bad_blk")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{56}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("hp0")),
                sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
              ),
              sexp(al_sym("tailcall"), "rt_w1d_sha256_midstate_slow", al_sym("blk"))
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{14352}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{32}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{48}, int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sha256_midstate_raw",
                sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
                sexp(al_sym("shr"), al_sym("blen"), int64_t{6}),
                al_sym("hp0")
              )
            )
          )
        )
      )
    )
  );
}

/// Finalize SHA-256 from precomputed 32-byte midstate over `hdr || span[mp_i64..mp_i64+mlen)` with total byte length
/// `pfx + len(hdr) + mlen`, writing `out_len` (`1..32`) bytes into `out_obj + 16` and scrubbing stack scratch.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sha256_from_mid_raw_routine() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_from_mid_raw",
      sexp(
        sexp(al_sym("st_p"), al_sym("i64")),
        sexp(al_sym("hdr_obj"), al_sym("i64")),
        sexp(al_sym("mp_i64"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64")),
        sexp(al_sym("pfx"), al_sym("i64")),
        sexp(al_sym("out_obj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("scratch"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{160})),
          sexp(
            al_sym("mblk"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{32})
          ),
          sexp(al_sym("sptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("st_p"))),
          sexp(
            al_sym("hp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("hdr_obj"), int64_t{16}))
          ),
          sexp(
            al_sym("hlen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hdr_obj")),
              int64_t{8}
            )
          ),
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_i64"))),
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("out_obj")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tot_tail"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("hlen"), al_sym("mlen"))
          ),
          sexp(
            al_sym("tot_bits_be"),
            al_sym("i64"),
            sexp(
              al_sym("bswap64"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pfx"), al_sym("tot_tail")), int64_t{3})
            )
          ),
          sexp(
            al_sym("shani"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0}
            )
          ),
          sexp(al_sym("wipe_n"), al_sym("i64"), int64_t{96})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{8},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), int64_t{8})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{16},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), int64_t{16})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{24},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sptr"), int64_t{24})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("tot_tail"), int64_t{56}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{8}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{16}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{24}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{32}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{40}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{48}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("hlen")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mblk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("hlen")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("hp"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("mblk"), al_sym("hlen")))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{8}), al_sym("mlen")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dst"),
                  al_sym("j"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), al_sym("j"))
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("mlen")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dst"),
                  al_sym("j"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("mp"), al_sym("j"))
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("mblk"),
              al_sym("tot_tail"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{56}, al_sym("tot_bits_be")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                al_sym("scratch"),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                al_sym("scratch"),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("fill"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("hpos"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("mpos"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("wipe_n"), int64_t{160}),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("hlen"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hlen"), int64_t{6}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_sha256_blocks_shani",
                    al_sym("scratch"),
                    sexp(al_sym("+"), al_sym("hdr_obj"), int64_t{16}),
                    al_sym("nb")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    al_sym("scratch"),
                    sexp(al_sym("+"), al_sym("hdr_obj"), int64_t{16}),
                    al_sym("nb")
                  )
                ),
                sexp(al_sym("set!"), al_sym("hpos"), sexp(al_sym("shl"), al_sym("nb"), int64_t{6}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("hrem"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), al_sym("hpos"))),
                sexp(al_sym("hsrc"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("hp"), al_sym("hpos"))),
                sexp(al_sym("hi"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("hi"), al_sym("hrem")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  al_sym("hi"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("hsrc"), al_sym("hi"))
                ),
                sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("fill"), al_sym("hrem"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("fill"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("fill")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("mlen"), al_sym("need")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("mblk"), al_sym("fill")))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("need")),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("dst"),
                        al_sym("k"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("mp"), al_sym("k"))
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_sha256_blocks_shani",
                        al_sym("scratch"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        al_sym("scratch"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("fill"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("mpos"), al_sym("need"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("mblk"), al_sym("fill")))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("mlen")),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("dst"),
                        al_sym("k"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("mp"), al_sym("k"))
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("set!"), al_sym("fill"), sexp(al_sym("+"), al_sym("fill"), al_sym("mlen"))),
                    sexp(al_sym("set!"), al_sym("mpos"), al_sym("mlen"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), sexp(al_sym("-"), al_sym("mlen"), al_sym("mpos")), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nb"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("mlen"), al_sym("mpos")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_sha256_blocks_shani",
                    al_sym("scratch"),
                    sexp(al_sym("+"), al_sym("mp_i64"), al_sym("mpos")),
                    al_sym("nb")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    al_sym("scratch"),
                    sexp(al_sym("+"), al_sym("mp_i64"), al_sym("mpos")),
                    al_sym("nb")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("mpos"),
                  sexp(al_sym("+"), al_sym("mpos"), sexp(al_sym("shl"), al_sym("nb"), int64_t{6}))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("mrem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlen"), al_sym("mpos"))),
                sexp(al_sym("msrc"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("mp"), al_sym("mpos"))),
                sexp(al_sym("mi"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("mi"), al_sym("mrem")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  sexp(al_sym("+"), al_sym("fill"), al_sym("mi")),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("msrc"), al_sym("mi"))
                ),
                sexp(al_sym("set!"), al_sym("mi"), sexp(al_sym("+"), al_sym("mi"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("fill"), sexp(al_sym("+"), al_sym("fill"), al_sym("mrem")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("mblk"),
              al_sym("fill"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("zi"), al_sym("i64"), sexp(al_sym("+"), al_sym("fill"), int64_t{1}))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("fill"), int64_t{56}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("zi"), int64_t{120}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("mblk"),
                      al_sym("zi"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("mblk"),
                    int64_t{120},
                    al_sym("tot_bits_be")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_sha256_blocks_shani",
                      al_sym("scratch"),
                      sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sha256_blocks_scalar",
                      al_sym("scratch"),
                      sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                      int64_t{2}
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("zi"), int64_t{56}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("mblk"),
                      al_sym("zi"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{1}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{56}, al_sym("tot_bits_be")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_sha256_blocks_shani",
                      al_sym("scratch"),
                      sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sha256_blocks_scalar",
                      al_sym("scratch"),
                      sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
                      int64_t{1}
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
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out_obj"), int64_t{16}))
            ),
            sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("wi"), int64_t{4}), al_sym("olen")),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("op"),
              al_sym("wi"),
              sexp(
                al_sym("bswap32"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), al_sym("wi"))
              )
            ),
            sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wi"), al_sym("olen")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("mblk"),
                int64_t{0},
                sexp(
                  al_sym("bswap32"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), al_sym("wi"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("olen"), al_sym("wi")))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("bi"), al_sym("rem")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("wi"), al_sym("bi")),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("mblk"), al_sym("bi"))
                  ),
                  sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scratch"))),
            sexp(al_sym("zi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("zi"), al_sym("wipe_n")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("zi"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{8}))
          )
        ),
        sexp(al_sym("fence")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("out_obj"), int64_t{2}))
        )
      )
    )
  );
}

/// Frameless tailcall entrypoint `bytes-sha256-from-midstate(st32, hdr, msg, prefix_bytes, out_len)` plus slow/error helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sha256_from_mid_builtin() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_mid_bad_arg",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_sha256_mid_bad_arg")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_from_mid_slow",
      sexp(
        sexp(al_sym("st32"), al_sym("val")),
        sexp(al_sym("hdr"), al_sym("val")),
        sexp(al_sym("msg"), al_sym("val")),
        sexp(al_sym("pfx_v"), al_sym("val")),
        sexp(al_sym("olen_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pfx"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("pfx_v")), int64_t{3})
          ),
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("olen_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hdr")), int64_t{2})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("ml"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hl"), al_sym("ml")), int64_t{8}),
                  int64_t{6}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("olen"))),
            sexp(
              al_sym("os"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st32")), int64_t{2})
            ),
            sexp(
              al_sym("oh"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hdr")), int64_t{2})
            ),
            sexp(
              al_sym("om"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
            ),
            sexp(
              al_sym("ml"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om")), int64_t{8})
            ),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_sha256_from_mid_raw",
            sexp(al_sym("+"), al_sym("os"), int64_t{16}),
            al_sym("oh"),
            sexp(al_sym("+"), al_sym("om"), int64_t{16}),
            al_sym("ml"),
            al_sym("pfx"),
            al_sym("oo")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_sha256_from_midstate",
      sexp(
        sexp(al_sym("st32"), al_sym("val")),
        sexp(al_sym("hdr"), al_sym("val")),
        sexp(al_sym("msg"), al_sym("val")),
        sexp(al_sym("pfx_v"), al_sym("val")),
        sexp(al_sym("olen_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("st32"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hdr"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pfx_v"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("olen_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("os0"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
            sexp(al_sym("oh0"), al_sym("i64"), sexp(al_sym("-"), al_sym("wh"), int64_t{2})),
            sexp(al_sym("om0"), al_sym("i64"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
            sexp(al_sym("pfx"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wp"), int64_t{3})),
            sexp(al_sym("olen"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("hlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oh0")), int64_t{8})
            ),
            sexp(
              al_sym("mlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om0")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os0")), int64_t{8}),
                int64_t{32}
              ),
              sexp(al_sym("<"), al_sym("pfx"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pfx"), int64_t{63}), int64_t{0}),
              sexp(al_sym(">"), al_sym("pfx"), int64_t{72057594037927936LL}),
              sexp(al_sym("<"), al_sym("olen"), int64_t{1}),
              sexp(al_sym(">"), al_sym("olen"), int64_t{32}),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("hlen"), al_sym("mlen")), int64_t{536870912})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_sha256_mid_bad_arg")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("olen"), int64_t{24}), int64_t{-8})
              ),
              sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("hp0")),
                sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sha256_from_mid_slow",
                al_sym("st32"),
                al_sym("hdr"),
                al_sym("msg"),
                al_sym("pfx_v"),
                al_sym("olen_v")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("op"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("olen")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("nxt")),
                int64_t{-8},
                int64_t{0}
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sha256_from_mid_raw",
                sexp(al_sym("+"), al_sym("os0"), int64_t{16}),
                al_sym("oh0"),
                sexp(al_sym("+"), al_sym("om0"), int64_t{16}),
                al_sym("mlen"),
                al_sym("pfx"),
                al_sym("hp0")
              )
            )
          )
        )
      )
    )
  );
}

/// Frameless tailcall entrypoint `bytes-sha256-slice(hdr, data, off, slen) -> str(32)` computing zero-copy
/// SHA-256(hdr || data[off..off+slen)) via the shared SHA-NI / scalar streaming core.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sha256_slice_builtin() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_slice_bad_arg",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_sha256_slice_bad_arg")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_slice_slow",
      sexp(
        sexp(al_sym("hdr"), al_sym("val")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("slen_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("slen_v")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hdr")), int64_t{2})
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hl"), al_sym("slen")), int64_t{8}),
                  int64_t{6}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{32})),
            sexp(
              al_sym("oh"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hdr")), int64_t{2})
            ),
            sexp(
              al_sym("od"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
            ),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_sha256_from_mid_raw",
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")),
            al_sym("oh"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("od"), int64_t{16}), al_sym("off")),
            al_sym("slen"),
            int64_t{0},
            al_sym("oo")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_sha256_slice",
      sexp(
        sexp(al_sym("hdr"), al_sym("val")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("slen_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hdr"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("data"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("slen_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("oh0"), al_sym("i64"), sexp(al_sym("-"), al_sym("wh"), int64_t{2})),
            sexp(al_sym("od0"), al_sym("i64"), sexp(al_sym("-"), al_sym("wd"), int64_t{2})),
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("slen"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3})),
            sexp(
              al_sym("hlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oh0")), int64_t{8})
            ),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("od0")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
              sexp(al_sym(">"), al_sym("off"), al_sym("dlen")),
              sexp(al_sym(">"), al_sym("slen"), sexp(al_sym("-"), al_sym("dlen"), al_sym("off"))),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("hlen"), al_sym("slen")), int64_t{536870912})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_sha256_slice_bad_arg")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{56}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("hp0")),
                sexp(al_sym("u>"), al_sym("nxt"), al_sym("lim"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sha256_slice_slow",
                al_sym("hdr"),
                al_sym("data"),
                al_sym("off_v"),
                al_sym("slen_v")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{14352}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{32}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{48}, int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sha256_from_mid_raw",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")),
                al_sym("oh0"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("od0"), int64_t{16}), al_sym("off")),
                al_sym("slen"),
                int64_t{0},
                al_sym("hp0")
              )
            )
          )
        )
      )
    )
  );
}

/// Sharded MADV_DONTDUMP cache acquisition and rollback helpers for QUIC v1 packet protection SecretSlots.
/// Bundle layout in SecretSlot `h`: `aead_key(16/32) || iv(12) || hp_key(16/32)` (44 B suite 1, 76 B suites 2..3).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_cache() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_gcm_abort",
      sexp(sexp(al_sym("ep"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ep"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("e"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ep")))),
        sexp(al_sym("call-void"), "rt_w1d_sslot_ent_lock", al_sym("e")),
        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{16}, int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{32}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{32}, al_sym("u")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("u"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w1d_sslot_ent_zero", al_sym("e"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_acquire",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("rawbuf"), al_sym("ptr")),
        sexp(al_sym("info"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{16}, int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("h"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("kl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
              int64_t{16},
              int64_t{32}
            )
          ),
          sexp(
            al_sym("want"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("kl"), int64_t{12}), al_sym("kl"))
          ),
          sexp(al_sym("calg"), al_sym("i64"), sexp(al_sym("+"), int64_t{30}, al_sym("suite"))),
          sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{4095})),
          sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h"), int64_t{12})),
          sexp(
            al_sym("hdr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
          ),
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{8})
          ),
          sexp(al_sym("hasc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("x64p"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("hasc"), int64_t{1}),
              sexp(al_sym("set!"), al_sym("x64p"), int64_t{1})
            )
          ),
          sexp(al_sym("aarch64"), sexp(al_sym("set!"), al_sym("hasc"), int64_t{1})),
          sexp(al_sym("portable"), sexp(al_sym("set!"), al_sym("hasc"), int64_t{0}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("gen"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tbl"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("idx"), int64_t{7}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                sexp(al_sym("=="), al_sym("suite"), int64_t{2})
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("hasc"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("c0"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{32})
                ),
                sexp(
                  al_sym("ctbl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("c0"), int64_t{0}),
                    al_sym("c0"),
                    sexp(al_sym("call"), "rt_w1d_sslot_gcm_table")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ctbl"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("sh"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("st_p"), al_sym("i64"), int64_t{1}),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("impl"),
                    sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                    sexp(
                      al_sym("portable"),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                        sexp(
                          al_sym("set!"),
                          al_sym("sh"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("shr"), al_sym("b"), int64_t{14}),
                              sexp(al_sym("shr"), al_sym("b"), int64_t{18})
                            ),
                            int64_t{15}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                            int64_t{0}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("set!"), al_sym("st_p"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sbase"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("ctbl"), sexp(al_sym("shl"), al_sym("sh"), int64_t{15}))
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{4}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("ep"),
                            al_sym("i64"),
                            sexp(
                              al_sym("+"),
                              al_sym("sbase"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("h"), al_sym("calg")), al_sym("k")),
                                  int64_t{15}
                                ),
                                int64_t{11}
                              )
                            )
                          ),
                          sexp(al_sym("e"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ep")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{0}),
                              al_sym("h")
                            ),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{8}),
                                al_sym("calg")
                              ),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{24}),
                                  al_sym("fl")
                                ),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{16}),
                                  int64_t{2}
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("st_p"), int64_t{0}),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                                al_sym("gen")
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{2}),
                                sexp(al_sym("ret"), int64_t{1})
                              ),
                              sexp(al_sym("ret"), int64_t{-1})
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_lock", al_sym("e")),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym("=="),
                                    sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{0}),
                                    al_sym("h")
                                  ),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{8}),
                                      al_sym("calg")
                                    ),
                                    sexp(
                                      al_sym("and"),
                                      sexp(
                                        al_sym("=="),
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{24}),
                                        al_sym("fl")
                                      ),
                                      sexp(
                                        al_sym("=="),
                                        sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{16}),
                                        int64_t{2}
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("=="),
                                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                                    al_sym("gen")
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("e"),
                                      int64_t{32},
                                      sexp(
                                        al_sym("+"),
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{32}),
                                        int64_t{1}
                                      )
                                    ),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{2}),
                                    sexp(al_sym("ret"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("ret"), int64_t{-1})
                                  )
                                )
                              ),
                              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e"))
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("call"), "rt_w1d_sslot_meta_len", al_sym("h")),
                        al_sym("want")
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(al_sym("call-void"), "rt_w1d_sslot_mark_shard", al_sym("sh")),
                    sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), int64_t{4}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("ep"),
                            al_sym("i64"),
                            sexp(
                              al_sym("+"),
                              al_sym("sbase"),
                              sexp(
                                al_sym("shl"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("h"), al_sym("calg")), al_sym("k")),
                                  int64_t{15}
                                ),
                                int64_t{11}
                              )
                            )
                          ),
                          sexp(al_sym("e"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ep")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{32}),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("call-void"), "rt_w1d_sslot_ent_lock", al_sym("e")),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{32}),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("got"),
                                    al_sym("i64"),
                                    sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("rawbuf"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("=="), al_sym("got"), al_sym("want")),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                                      al_sym("gen")
                                    )
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("!="),
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{16}),
                                        int64_t{0}
                                      ),
                                      sexp(al_sym("call-void"), "rt_w1d_sslot_ent_zero", al_sym("e"))
                                    ),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{8}, al_sym("calg")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{24}, al_sym("fl")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{32}, int64_t{1}),
                                    sexp(
                                      al_sym("memcpy"),
                                      sexp(al_sym("ptr+"), al_sym("e"), int64_t{40}),
                                      sexp(al_sym("ptr+"), al_sym("rawbuf"), al_sym("kl")),
                                      int64_t{12}
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("or"),
                                        sexp(al_sym("=="), al_sym("suite"), int64_t{2}),
                                        sexp(al_sym("=="), al_sym("x64p"), int64_t{0})
                                      ),
                                      sexp(
                                        al_sym("memcpy"),
                                        sexp(al_sym("ptr+"), al_sym("e"), int64_t{1600}),
                                        sexp(al_sym("ptr+"), al_sym("rawbuf"), sexp(al_sym("+"), al_sym("kl"), int64_t{12})),
                                        al_sym("kl")
                                      )
                                    ),
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{16}, int64_t{1}),
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{0}, al_sym("h")),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{1}),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("info"),
                                      int64_t{16},
                                      sexp(al_sym("ptr->i64"), al_sym("rawbuf"))
                                    ),
                                    sexp(al_sym("ret"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rawbuf"), int64_t{96}),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("ret"), int64_t{-1})
                                  )
                                )
                              )
                            ),
                            sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e"))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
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
                al_sym("bp"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_borrow",
                  al_sym("h"),
                  al_sym("want"),
                  al_sym("rawbuf")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bp"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{16}, al_sym("bp")),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    )
  );
}

/// RFC 9001 Section 5 header protection (AES-128/256-ECB & ChaCha20), AEAD slow dispatch, and RFC 9000 App A.3 PN.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_decode_pn",
      sexp(
        sexp(al_sym("largest"), al_sym("i64")),
        sexp(al_sym("trunc_pn"), al_sym("i64")),
        sexp(al_sym("pn_len"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("exp_pn"), al_sym("i64"), sexp(al_sym("+"), al_sym("largest"), int64_t{1})),
          sexp(
            al_sym("pn_win"),
            al_sym("i64"),
            sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("shl"), al_sym("pn_len"), int64_t{3}))
          ),
          sexp(
            al_sym("pn_hwin"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("pn_win"), int64_t{1})
          ),
          sexp(al_sym("pn_mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("pn_win"), int64_t{1})),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{62})),
          sexp(
            al_sym("cand"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                al_sym("exp_pn"),
                sexp(al_sym("xor"), al_sym("pn_mask"), int64_t{-1})
              ),
              sexp(al_sym("and"), al_sym("trunc_pn"), al_sym("pn_mask"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("<="),
              al_sym("cand"),
              sexp(al_sym("-"), al_sym("exp_pn"), al_sym("pn_hwin"))
            ),
            sexp(al_sym("<"), al_sym("cand"), sexp(al_sym("-"), al_sym("lim"), al_sym("pn_win")))
          ),
          sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("cand"), al_sym("pn_win")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym(">"),
              al_sym("cand"),
              sexp(al_sym("+"), al_sym("exp_pn"), al_sym("pn_hwin"))
            ),
            sexp(al_sym(">="), al_sym("cand"), al_sym("pn_win"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("-"), al_sym("cand"), al_sym("pn_win")))
        ),
        sexp(al_sym("ret"), al_sym("cand"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_hp",
      sexp(
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("hpp"), al_sym("i64")),
        sexp(al_sym("cep"), al_sym("i64")),
        sexp(al_sym("cmode"), al_sym("i64")),
        sexp(al_sym("samplep"), al_sym("i64")),
        sexp(al_sym("maskp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c5"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("impl"),
            sexp(al_sym("x86-64"), sexp(al_sym("set!"), al_sym("c5"), int64_t{1})),
            sexp(al_sym("portable"), sexp(al_sym("set!"), al_sym("c5"), int64_t{0}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
              sexp(al_sym("!="), al_sym("c5"), int64_t{0}),
              sexp(al_sym("!="), al_sym("cep"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("hpp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("samplep")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("maskp")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{24},
                sexp(al_sym("+"), al_sym("cep"), int64_t{1536})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("cmode")),
              sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx"))),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("kp_use"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cep"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("cmode"), int64_t{2})
                  ),
                  sexp(al_sym("+"), al_sym("cep"), int64_t{1600}),
                  al_sym("hpp")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp_use")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("samplep")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("maskp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, int64_t{0}),
                sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_aes_ecb_enc_sw_run",
                  al_sym("kp_use"),
                  int64_t{10},
                  al_sym("samplep"),
                  al_sym("maskp")
                ),
                sexp(al_sym("call-void"), "rt_w1d_aes_scrub_stack")
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suite"), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("kp_use"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("cep"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("cmode"), int64_t{2})
                ),
                sexp(al_sym("+"), al_sym("cep"), int64_t{1600}),
                al_sym("hpp")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp_use")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("samplep")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("maskp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, int64_t{14}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, int64_t{0}),
              sexp(al_sym("call"), "rt_aead_aes_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_aes_ecb_enc_sw_run",
                al_sym("kp_use"),
                int64_t{14},
                al_sym("samplep"),
                al_sym("maskp")
              ),
              sexp(al_sym("call-void"), "rt_w1d_aes_scrub_stack")
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ctr"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("samplep")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_chacha20_block_sw",
          al_sym("hpp"),
          sexp(al_sym("+"), al_sym("samplep"), int64_t{4}),
          al_sym("ctr"),
          al_sym("blk")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("maskp")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("blk"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("blk"), int64_t{64})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_aead",
      sexp(
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("cep"), al_sym("i64")),
        sexp(al_sym("cmode"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("plen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("tagp"), al_sym("i64")),
        sexp(al_sym("isdec"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
          sexp(al_sym("=="), al_sym("suite"), int64_t{2})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("np")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("ap")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("ip")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("plen")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{48}, al_sym("op")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{56}, al_sym("tagp")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, al_sym("isdec")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, al_sym("fl")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, int64_t{12}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{88}, al_sym("cep")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{96}, al_sym("cmode")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("call"), "rt_aead_aes128_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("call"), "rt_aead_aes256_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_w1d_aes_gcm_sw",
                al_sym("ctx"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                  int64_t{10},
                  int64_t{14}
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{68}), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{88}))),
          sexp(
            al_sym("call-void"),
            "rt_w1d_cc_ctx_init",
            al_sym("ctx"),
            al_sym("kp"),
            al_sym("np"),
            al_sym("ap"),
            al_sym("alen")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_w1d_cc_aead_hw",
              al_sym("ctx"),
              al_sym("ip"),
              al_sym("plen"),
              al_sym("op"),
              al_sym("isdec")
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("otk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_chacha20_block_sw",
          al_sym("kp"),
          al_sym("np"),
          int64_t{0},
          al_sym("otk")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_chacha20_xor_sw",
                al_sym("kp"),
                al_sym("np"),
                int64_t{1},
                al_sym("ip"),
                al_sym("plen"),
                al_sym("op")
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_poly1305_aead",
              al_sym("otk"),
              al_sym("ap"),
              al_sym("alen"),
              al_sym("op"),
              al_sym("plen"),
              al_sym("tagp")
            ),
            sexp(al_sym("set!"), al_sym("ok"), int64_t{1})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tag"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
            sexp(
              al_sym("call-void"),
              "rt_w1d_poly1305_aead",
              al_sym("otk"),
              al_sym("ap"),
              al_sym("alen"),
              al_sym("ip"),
              al_sym("plen"),
              sexp(al_sym("ptr->i64"), al_sym("tag"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_aead_tag_eq",
                  sexp(al_sym("ptr->i64"), al_sym("tag")),
                  al_sym("tagp")
                ),
                int64_t{1}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_chacha20_xor_sw",
                    al_sym("kp"),
                    al_sym("np"),
                    int64_t{1},
                    al_sym("ip"),
                    al_sym("plen"),
                    al_sym("op")
                  )
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{1})
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tag"), int64_t{16})
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("otk"), int64_t{64}),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    )
  );
}

/// Raw-pointer QUIC v1 packet seal executor (`rt_w1d_sslot_quic_seal_exec`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_seal_exec() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_seal_exec",
      sexp(
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("pn"), al_sym("i64")),
        sexp(al_sym("pn_off"), al_sym("i64")),
        sexp(al_sym("pn_len"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("pt_len"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
          sexp(al_sym("rawbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
          sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
          sexp(
            al_sym("acq"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_sslot_quic_acquire",
              al_sym("h"),
              al_sym("suite"),
              al_sym("fl"),
              al_sym("rawbuf"),
              al_sym("info")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("acq"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cep"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
            ),
            sexp(
              al_sym("cmode"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{8})
            ),
            sexp(
              al_sym("basep"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{16})
            ),
            sexp(
              al_sym("kl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                int64_t{16},
                int64_t{32}
              )
            ),
            sexp(
              al_sym("kp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                int64_t{0},
                al_sym("basep")
              )
            ),
            sexp(
              al_sym("ivp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                sexp(al_sym("+"), al_sym("cep"), int64_t{40}),
                sexp(al_sym("+"), al_sym("basep"), al_sym("kl"))
              )
            ),
            sexp(
              al_sym("hpp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                sexp(al_sym("+"), al_sym("cep"), int64_t{1600}),
                sexp(al_sym("+"), al_sym("basep"), sexp(al_sym("+"), al_sym("kl"), int64_t{12}))
              )
            ),
            sexp(
              al_sym("hdr_len"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("pn_off"), al_sym("pn_len"))
            ),
            sexp(al_sym("optr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op"))),
            sexp(al_sym("iv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ivp"))),
            sexp(
              al_sym("b0"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("optr"), int64_t{0})
                  ),
                  int64_t{252}
                ),
                sexp(al_sym("-"), al_sym("pn_len"), int64_t{1})
              )
            ),
            sexp(al_sym("nonce"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("mask"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("ok"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("mc"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("optr"),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("b0"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pn_len"), int64_t{4}),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("pn_off"))),
              int64_t{0},
              sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("pn")))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("pn_len")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("pn_off"), al_sym("j")))
                  ),
                  int64_t{0},
                  sexp(
                    al_sym("trunc"),
                    al_sym("i8"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("shr"),
                        al_sym("pn"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("-"), sexp(al_sym("-"), al_sym("pn_len"), int64_t{1}), al_sym("j")),
                          int64_t{3}
                        )
                      ),
                      int64_t{255}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("nonce"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("nonce"),
            int64_t{4},
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{4})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("bswap32"),
                    sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("pn"), int64_t{32}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("nonce"),
            int64_t{8},
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{8})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("pn")))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                sexp(al_sym("=="), al_sym("suite"), int64_t{2})
              ),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{8},
                sexp(al_sym("ptr->i64"), al_sym("nonce"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("op")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("hdr_len")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("ip")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("pt_len")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{48},
                sexp(al_sym("+"), al_sym("op"), al_sym("hdr_len"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{56},
                sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("hdr_len"), al_sym("pt_len")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, al_sym("fl")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, int64_t{12}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{88}, al_sym("cep")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{96}, al_sym("cmode")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("ok"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                  sexp(al_sym("call"), "rt_aead_aes128_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx"))),
                  sexp(al_sym("call"), "rt_aead_aes256_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("ok"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_quic_aead",
                al_sym("suite"),
                al_sym("fl"),
                al_sym("kp"),
                al_sym("cep"),
                al_sym("cmode"),
                sexp(al_sym("ptr->i64"), al_sym("nonce")),
                al_sym("op"),
                al_sym("hdr_len"),
                al_sym("ip"),
                al_sym("pt_len"),
                sexp(al_sym("+"), al_sym("op"), al_sym("hdr_len")),
                sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("hdr_len"), al_sym("pt_len"))),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b0_mask"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    int64_t{31},
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("b0"), int64_t{3}), int64_t{16})
                  )
                ),
                sexp(al_sym("c5"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("x86-64"), sexp(al_sym("set!"), al_sym("c5"), int64_t{1})),
                sexp(al_sym("portable"), sexp(al_sym("set!"), al_sym("c5"), int64_t{0}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("c5"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("cep"), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("ectx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ectx"), int64_t{0}, al_sym("hpp")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ectx"),
                    int64_t{8},
                    sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("pn_off"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ectx"),
                    int64_t{16},
                    sexp(al_sym("ptr->i64"), al_sym("mask"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ectx"),
                    int64_t{24},
                    sexp(al_sym("+"), al_sym("cep"), int64_t{1536})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ectx"), int64_t{32}, al_sym("cmode")),
                  sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ectx")))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sslot_quic_hp",
                  al_sym("suite"),
                  al_sym("fl"),
                  al_sym("hpp"),
                  al_sym("cep"),
                  al_sym("cmode"),
                  sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("pn_off"), int64_t{4})),
                  sexp(al_sym("ptr->i64"), al_sym("mask"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("optr"),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("xor"),
                    al_sym("b0"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("mask"), int64_t{0})
                      ),
                      al_sym("b0_mask")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pn_len"), int64_t{4}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pptr"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("pn_off")))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("pptr"),
                    int64_t{0},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("pptr"), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("mask"), int64_t{1})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("pn_len")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("pptr"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("pn_off"), al_sym("j")))
                          )
                        ),
                        sexp(
                          al_sym("cur"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("pptr"), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("pptr"),
                        int64_t{0},
                        sexp(
                          al_sym("trunc"),
                          al_sym("i8"),
                          sexp(
                            al_sym("xor"),
                            al_sym("cur"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("mask"),
                                sexp(al_sym("+"), int64_t{1}, al_sym("j"))
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("set!"),
                al_sym("mc"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cep"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
                sexp(al_sym("!="), al_sym("mc"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{1}),
                sexp(al_sym("!="), al_sym("ok"), int64_t{1})
              ),
              sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_abort", al_sym("cep")),
              sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_release", al_sym("cep"), al_sym("cmode"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("basep"), sexp(al_sym("ptr->i64"), al_sym("rawbuf"))),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rawbuf"), int64_t{96})
          ),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("nonce"), int64_t{0}, int64_t{0}),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("nonce"), int64_t{8}, int64_t{0}),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("mask"), int64_t{0}, int64_t{0}),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("mask"), int64_t{8}, int64_t{0}),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    )
  );
}

/// Zero-allocation QUIC v1 packet seal builtin entrypoints (`secret-slot-quic-1rtt-seal-into`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_seal_into() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_seal_into",
      sexp(
        sexp(al_sym("affine"), al_sym("i64")),
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("suitev"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("pnv"), al_sym("val")),
        sexp(al_sym("pnoffv"), al_sym("val")),
        sexp(al_sym("pnlenv"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val")),
        sexp(al_sym("ptlenv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pkt"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pt"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("suitev"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pnoffv"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pnlenv"))),
          sexp(al_sym("wpl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ptlenv")))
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
                sexp(al_sym("or"), al_sym("ws"), al_sym("wh")),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wo"), al_sym("wl")), al_sym("wpl"))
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
              al_sym("pn"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("pnv"))
            ),
            sexp(al_sym("suite"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("pn_off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("pn_len"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3})),
            sexp(al_sym("pt_len"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wpl"), int64_t{3})),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("srclen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
            ),
            sexp(
              al_sym("same"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("u32lim"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{32}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("suite"), int64_t{1}),
              sexp(al_sym(">"), al_sym("suite"), int64_t{3}),
              sexp(al_sym("<"), al_sym("pn"), int64_t{0}),
              sexp(al_sym(">="), al_sym("pn"), sexp(al_sym("shl"), int64_t{1}, int64_t{62}))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("pn_off"), int64_t{1}),
              sexp(al_sym("<"), al_sym("pn_len"), int64_t{1}),
              sexp(al_sym(">"), al_sym("pn_len"), int64_t{4}),
              sexp(al_sym("<"), al_sym("pt_len"), int64_t{0}),
              sexp(al_sym("<"), sexp(al_sym("+"), al_sym("pn_len"), al_sym("pt_len")), int64_t{4})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("pt_len"), al_sym("u32lim")),
              sexp(al_sym(">"), al_sym("pn_off"), sexp(al_sym("-"), al_sym("dlen"), al_sym("pn_len")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("pt_len"), al_sym("u32lim")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr_len"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("pn_off"), al_sym("pn_len"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("hdr_len"), al_sym("u32lim")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), sexp(al_sym("-"), al_sym("dlen"), al_sym("hdr_len")), int64_t{16}),
                sexp(
                  al_sym(">"),
                  al_sym("pt_len"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("dlen"), al_sym("hdr_len")), int64_t{16})
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("same"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("pt_len"), al_sym("srclen")),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  al_sym("pt_len"),
                  sexp(al_sym("-"), al_sym("srclen"), al_sym("hdr_len"))
                ),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
                sexp(al_sym("reuse"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("obj"), al_sym("i64"), int64_t{0}),
                sexp(
                  al_sym("dobj"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pkt")), int64_t{5})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u>="), al_sym("dobj"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                        sexp(al_sym("u<"), al_sym("dobj"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                      )
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w1d_vec_writable", al_sym("dobj")),
                      int64_t{1}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("reuse"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      int64_t{2},
                      sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("hdr_len"), al_sym("pt_len")), int64_t{4})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("reuse"), int64_t{0}),
                      sexp(
                        al_sym("shr"),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{23}), int64_t{-8}),
                        int64_t{6}
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
                sexp(
                  al_sym("set!"),
                  al_sym("obj"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pkt")), int64_t{5})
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
                  sexp(al_sym("set!"), al_sym("obj"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dsrc"),
                        al_sym("i64"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pkt")), int64_t{5})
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
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("dsrc")),
                          int64_t{0}
                        ),
                        int64_t{-5}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("res"),
                    al_sym("val"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
                  ),
                  sexp(
                    al_sym("ip"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("pt")), int64_t{11}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("same"), int64_t{1}),
                        al_sym("hdr_len"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("op"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{11})
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_sslot_quic_seal_exec",
                      al_sym("suite"),
                      al_sym("h"),
                      al_sym("pn"),
                      al_sym("pn_off"),
                      al_sym("pn_len"),
                      al_sym("ip"),
                      al_sym("pt_len"),
                      al_sym("op")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{1}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sslot_zero_bytes",
                        sexp(al_sym("i64->ptr"), al_sym("op")),
                        sexp(al_sym("+"), al_sym("hdr_len"), sexp(al_sym("+"), al_sym("pt_len"), int64_t{16}))
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(al_sym("ret"), al_sym("res"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_quic_1rtt_seal_into",
      sexp(
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("suite"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("pn"), al_sym("val")),
        sexp(al_sym("pnoff"), al_sym("val")),
        sexp(al_sym("pnlen"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val")),
        sexp(al_sym("ptlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_quic_seal_into",
        int64_t{0},
        al_sym("pkt"),
        al_sym("suite"),
        al_sym("h"),
        al_sym("pn"),
        al_sym("pnoff"),
        al_sym("pnlen"),
        al_sym("pt"),
        al_sym("ptlen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_secret_slot_quic_1rtt_seal_into",
      sexp(
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("suite"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("pn"), al_sym("val")),
        sexp(al_sym("pnoff"), al_sym("val")),
        sexp(al_sym("pnlen"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val")),
        sexp(al_sym("ptlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_quic_seal_into",
        int64_t{1},
        al_sym("pkt"),
        al_sym("suite"),
        al_sym("h"),
        al_sym("pn"),
        al_sym("pnoff"),
        al_sym("pnlen"),
        al_sym("pt"),
        al_sym("ptlen")
      )
    )
  );
}

/// Raw-pointer QUIC v1 packet open executor (`rt_w1d_sslot_quic_open_exec`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_open_exec() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_open_exec",
      sexp(
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("largest"), al_sym("i64")),
        sexp(al_sym("pn_off"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("pkt_len"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
          sexp(al_sym("rawbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
          sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
          sexp(
            al_sym("acq"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_sslot_quic_acquire",
              al_sym("h"),
              al_sym("suite"),
              al_sym("fl"),
              al_sym("rawbuf"),
              al_sym("info")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("acq"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cep"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
            ),
            sexp(
              al_sym("cmode"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{8})
            ),
            sexp(
              al_sym("basep"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{16})
            ),
            sexp(
              al_sym("kl"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                int64_t{16},
                int64_t{32}
              )
            ),
            sexp(
              al_sym("kp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                int64_t{0},
                al_sym("basep")
              )
            ),
            sexp(
              al_sym("ivp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                sexp(al_sym("+"), al_sym("cep"), int64_t{40}),
                sexp(al_sym("+"), al_sym("basep"), al_sym("kl"))
              )
            ),
            sexp(
              al_sym("hpp"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{2}),
                sexp(al_sym("+"), al_sym("cep"), int64_t{1600}),
                sexp(al_sym("+"), al_sym("basep"), sexp(al_sym("+"), al_sym("kl"), int64_t{12}))
              )
            ),
            sexp(al_sym("nonce"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("mask"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("sptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
            sexp(al_sym("optr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op"))),
            sexp(al_sym("iv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ivp"))),
            sexp(al_sym("c5"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(al_sym("x86-64"), sexp(al_sym("set!"), al_sym("c5"), int64_t{1})),
            sexp(al_sym("portable"), sexp(al_sym("set!"), al_sym("c5"), int64_t{0}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("c5"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("cep"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ectx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ectx"), int64_t{0}, al_sym("hpp")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ectx"),
                int64_t{8},
                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("+"), al_sym("pn_off"), int64_t{4}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ectx"),
                int64_t{16},
                sexp(al_sym("ptr->i64"), al_sym("mask"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ectx"),
                int64_t{24},
                sexp(al_sym("+"), al_sym("cep"), int64_t{1536})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ectx"), int64_t{32}, al_sym("cmode")),
              sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ectx")))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sslot_quic_hp",
              al_sym("suite"),
              al_sym("fl"),
              al_sym("hpp"),
              al_sym("cep"),
              al_sym("cmode"),
              sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("+"), al_sym("pn_off"), int64_t{4})),
              sexp(al_sym("ptr->i64"), al_sym("mask"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("prot_b0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sptr"), int64_t{0})
                )
              ),
              sexp(
                al_sym("b0_mask"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  int64_t{31},
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("prot_b0"), int64_t{3}), int64_t{16})
                )
              ),
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  al_sym("prot_b0"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("mask"), int64_t{0})
                    ),
                    al_sym("b0_mask")
                  )
                )
              ),
              sexp(
                al_sym("pn_len"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("and"), al_sym("b0"), int64_t{3}), int64_t{1})
              ),
              sexp(
                al_sym("hdr_len"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("pn_off"), al_sym("pn_len"))
              ),
              sexp(
                al_sym("pt_len"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("pkt_len"), al_sym("hdr_len")), int64_t{16})
              ),
              sexp(al_sym("trunc_pn"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("op"), al_sym("sp")),
                sexp(al_sym(">"), al_sym("pn_off"), int64_t{1})
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), int64_t{1})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), int64_t{1})),
                sexp(al_sym("-"), al_sym("pn_off"), int64_t{1})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("optr"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("b0"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pn_len"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pnb32"),
                    al_sym("i32"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), al_sym("pn_off"))),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("mask"), int64_t{1})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("pn_off"))),
                  int64_t{0},
                  al_sym("pnb32")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("trunc_pn"),
                  sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("bswap32"), al_sym("pnb32")))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("pn_len")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pnb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("+"), al_sym("pn_off"), al_sym("j")))
                              ),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("mask"),
                              sexp(al_sym("+"), int64_t{1}, al_sym("j"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("trunc_pn"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("trunc_pn"), int64_t{8}), al_sym("pnb"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("pn_off"), al_sym("j")))
                      ),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("pnb"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("full_pn"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_quic_decode_pn",
                    al_sym("largest"),
                    al_sym("trunc_pn"),
                    al_sym("pn_len")
                  )
                ),
                sexp(al_sym("ok"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("aead_ran"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("mc"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("full_pn"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("full_pn"), sexp(al_sym("shl"), int64_t{1}, int64_t{62}))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("nonce"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("nonce"),
                    int64_t{4},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{4})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("bswap32"),
                            sexp(
                              al_sym("trunc"),
                              al_sym("i32"),
                              sexp(al_sym("shr"), al_sym("full_pn"), int64_t{32})
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("nonce"),
                    int64_t{8},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("iv"), int64_t{8})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("full_pn")))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                        sexp(al_sym("=="), al_sym("suite"), int64_t{2})
                      ),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("ctx"),
                        int64_t{8},
                        sexp(al_sym("ptr->i64"), al_sym("nonce"))
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("op")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("hdr_len")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("ctx"),
                        int64_t{32},
                        sexp(al_sym("+"), al_sym("sp"), al_sym("hdr_len"))
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("pt_len")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("ctx"),
                        int64_t{48},
                        sexp(al_sym("+"), al_sym("op"), al_sym("hdr_len"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("ctx"),
                        int64_t{56},
                        sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("+"), al_sym("hdr_len"), al_sym("pt_len")))
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, int64_t{1}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, al_sym("fl")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, int64_t{12}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{88}, al_sym("cep")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{96}, al_sym("cmode")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("ok"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                          sexp(al_sym("call"), "rt_aead_aes128_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx"))),
                          sexp(al_sym("call"), "rt_aead_aes256_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("ok"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_sslot_quic_aead",
                        al_sym("suite"),
                        al_sym("fl"),
                        al_sym("kp"),
                        al_sym("cep"),
                        al_sym("cmode"),
                        sexp(al_sym("ptr->i64"), al_sym("nonce")),
                        al_sym("op"),
                        al_sym("hdr_len"),
                        sexp(al_sym("+"), al_sym("sp"), al_sym("hdr_len")),
                        al_sym("pt_len"),
                        sexp(al_sym("+"), al_sym("op"), al_sym("hdr_len")),
                        sexp(al_sym("+"), al_sym("sp"), sexp(al_sym("+"), al_sym("hdr_len"), al_sym("pt_len"))),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("aead_ran"), int64_t{1})
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("set!"),
                    al_sym("mc"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("cep"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
                    sexp(al_sym("!="), al_sym("mc"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("cmode"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("aead_ran"), int64_t{0})
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_abort", al_sym("cep")),
                  sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_release", al_sym("cep"), al_sym("cmode"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("basep"), sexp(al_sym("ptr->i64"), al_sym("rawbuf"))),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rawbuf"), int64_t{96})
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("nonce"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("nonce"), int64_t{8}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("mask"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("mask"), int64_t{8}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("op"), sexp(al_sym("-"), al_sym("pkt_len"), int64_t{16}))
                    ),
                    int64_t{0},
                    al_sym("full_pn")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("op"), sexp(al_sym("-"), al_sym("pkt_len"), int64_t{8}))
                    ),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("hdr_len"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("op"), sexp(al_sym("-"), al_sym("pkt_len"), int64_t{4}))
                    ),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("pt_len"))
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(al_sym("call-void"), "rt_w1d_sslot_zero_bytes", al_sym("optr"), al_sym("pkt_len")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// Zero-allocation QUIC v1 packet open builtin entrypoints (`secret-slot-quic-1rtt-open-into`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_quic_open_into() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_quic_open_into",
      sexp(
        sexp(al_sym("affine"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("suitev"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("largestv"), al_sym("val")),
        sexp(al_sym("pnoffv"), al_sym("val")),
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("pktlenv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pkt"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("suitev"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pnoffv"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pktlenv")))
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
                sexp(al_sym("or"), al_sym("ws"), al_sym("wh")),
                sexp(al_sym("or"), al_sym("wo"), al_sym("wl"))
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
              al_sym("largest"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("largestv"))
            ),
            sexp(al_sym("suite"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("pn_off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("pkt_len"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3})),
            sexp(
              al_sym("dlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
            ),
            sexp(
              al_sym("srclen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
            ),
            sexp(al_sym("u32lim"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{32}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("suite"), int64_t{1}),
              sexp(al_sym(">"), al_sym("suite"), int64_t{3}),
              sexp(al_sym("<"), al_sym("largest"), int64_t{-1}),
              sexp(al_sym(">="), al_sym("largest"), sexp(al_sym("shl"), int64_t{1}, int64_t{62}))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("pn_off"), int64_t{1}),
              sexp(al_sym("<"), al_sym("pkt_len"), int64_t{0}),
              sexp(al_sym(">"), al_sym("pkt_len"), al_sym("srclen")),
              sexp(al_sym(">"), al_sym("pkt_len"), al_sym("dlen"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), al_sym("pn_off"), sexp(al_sym("-"), al_sym("u32lim"), int64_t{4})),
              sexp(al_sym(">="), al_sym("pkt_len"), al_sym("u32lim"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
              sexp(al_sym("reuse"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("obj"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("dobj"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{5})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>="), al_sym("dobj"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                      sexp(al_sym("u<"), al_sym("dobj"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                    )
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1d_vec_writable", al_sym("dobj")),
                    int64_t{1}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("reuse"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("pkt_len"), int64_t{21}),
                sexp(al_sym(">"), al_sym("pn_off"), sexp(al_sym("-"), al_sym("pkt_len"), int64_t{20}))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
                    sexp(al_sym(">"), al_sym("pkt_len"), int64_t{0})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sslot_zero_bytes",
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{11})
                    ),
                    al_sym("pkt_len")
                  )
                ),
                sexp(al_sym("ret"), sexp(nullptr))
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
                  sexp(al_sym("+"), int64_t{2}, sexp(al_sym("shr"), al_sym("pkt_len"), int64_t{4})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("reuse"), int64_t{0}),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("dlen"), int64_t{23}), int64_t{-8}),
                      int64_t{6}
                    ),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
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
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dsrc")),
                        int64_t{0}
                      ),
                      int64_t{-5}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
                ),
                sexp(
                  al_sym("sp"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("pkt")), int64_t{11})
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{11})
                ),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_quic_open_exec",
                    al_sym("suite"),
                    al_sym("h"),
                    al_sym("largest"),
                    al_sym("pn_off"),
                    al_sym("sp"),
                    al_sym("op"),
                    al_sym("pkt_len")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{1}),
                sexp(al_sym("ret"), al_sym("res"))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_quic_1rtt_open_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("suite"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("largest"), al_sym("val")),
        sexp(al_sym("pnoff"), al_sym("val")),
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("pktlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_quic_open_into",
        int64_t{0},
        al_sym("dst"),
        al_sym("suite"),
        al_sym("h"),
        al_sym("largest"),
        al_sym("pnoff"),
        al_sym("pkt"),
        al_sym("pktlen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_secret_slot_quic_1rtt_open_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("suite"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("largest"), al_sym("val")),
        sexp(al_sym("pnoff"), al_sym("val")),
        sexp(al_sym("pkt"), al_sym("val")),
        sexp(al_sym("pktlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_quic_open_into",
        int64_t{1},
        al_sym("dst"),
        al_sym("suite"),
        al_sym("h"),
        al_sym("largest"),
        al_sym("pnoff"),
        al_sym("pkt"),
        al_sym("pktlen")
      )
    )
  );
}

/// Complete keyed HMAC-SHA256, SHA-256 midstate & QUIC 1-RTT routine list merged into `xa-air-rt-w1d-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_hmac_init_raw_routine(),
      xa_air_rt_w1d_hmac_init_builtin(),
      xa_air_rt_w1d_hmac_mac_raw_routine(),
      xa_air_rt_w1d_hmac_mac_builtin(),
      xa_air_rt_w1d_sha256_midstate_routines(),
      xa_air_rt_w1d_sha256_from_mid_raw_routine(),
      xa_air_rt_w1d_sha256_from_mid_builtin(),
      xa_air_rt_w1d_sha256_slice_builtin(),
      xa_air_rt_w1d_sslot_quic_cache(),
      xa_air_rt_w1d_sslot_quic_ops(),
      xa_air_rt_w1d_sslot_quic_seal_exec(),
      xa_air_rt_w1d_sslot_quic_seal_into(),
      xa_air_rt_w1d_sslot_quic_open_exec(),
      xa_air_rt_w1d_sslot_quic_open_into()
    )
  );
}

