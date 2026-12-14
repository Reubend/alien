// [Alien pure view (cpp) | 34 fns, 0 structs | 0 effectful]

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

/// Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table.
[[nodiscard]] AlVal xa_air_rt_w1d_siv_data() {
  return sexp(
    sexp(
      al_sym("data"),
      "rt_d_sslot_hdr",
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
    sexp(
      al_sym("data"),
      "rt_d_sslot_bad",
      "string",
      "secret-slot: invalid handle, length, algorithm, or table full\n"
    ),
    sexp(al_sym("data"), "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"),
    sexp(al_sym("data"), "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"),
    sexp(al_sym("data"), "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"),
    sexp(
      al_sym("data"),
      "rt_d_eb_escape",
      "string",
      "ext-bytes: cannot escape thread-local host-mapped view\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_eb_bad_thr",
      "string",
      "ext-bytes: host registration/wrap rejected on this thread\n"
    )
  );
}

// local
[[nodiscard]] AlVal xa_air_rt_w1d_siv_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_siv_rev16",
      sexp(sexp(al_sym("src"), al_sym("i64")), sexp(al_sym("dst"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{16}),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("dst"),
            al_sym("i"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              al_sym("sp"),
              sexp(al_sym("-"), int64_t{15}, al_sym("i"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_siv_mulx_ghash",
      sexp(sexp(al_sym("h"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("lsb"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("h"), int64_t{15})
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("lsb"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{15})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("h"), al_sym("i"))
                )
              ),
              sexp(
                al_sym("prev"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("h"),
                    sexp(al_sym("-"), al_sym("i"), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("h"),
              al_sym("i"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("cur"), int64_t{1}),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("prev"), int64_t{1}), int64_t{7})
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b0"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("h"), int64_t{0})
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("h"),
            int64_t{0},
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(al_sym("xor"), al_sym("b0"), sexp(al_sym("and"), int64_t{225}, al_sym("mask")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_siv_pv_buf",
      sexp(
        sexp(al_sym("acc"), al_sym("ptr")),
        sexp(al_sym("h"), al_sym("ptr")),
        sexp(al_sym("p"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("rev"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("off"), int64_t{16}), al_sym("n")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_siv_rev16",
            sexp(al_sym("+"), al_sym("p"), al_sym("off")),
            al_sym("rev")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("acc"),
            int64_t{0},
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{0}),
              sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("rev"), int64_t{0}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("acc"),
            int64_t{8},
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{8}),
              sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("rev"), int64_t{8}))
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("acc"), al_sym("h")),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("off")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("memcpy"),
              al_sym("blk"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("off"))),
              al_sym("rem")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_siv_rev16",
              sexp(al_sym("ptr->i64"), al_sym("blk")),
              al_sym("rev")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("acc"),
              int64_t{0},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{0}),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("rev"), int64_t{0}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("acc"),
              int64_t{8},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{8}),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("rev"), int64_t{8}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("acc"), al_sym("h"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("blk"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rev"), int64_t{16})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_siv_ctr_sw",
      sexp(
        sexp(al_sym("rk"), al_sym("ptr")),
        sexp(al_sym("ctr"), al_sym("ptr")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("ilen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ks"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("ilen")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_aes_enc_sw",
            al_sym("rk"),
            int64_t{14},
            sexp(al_sym("ptr->i64"), al_sym("ctr")),
            sexp(al_sym("ptr->i64"), al_sym("ks"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c32"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("ctr"), int64_t{0})
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("ctr"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("c32"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("ilen"), al_sym("off"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{16}),
              sexp(al_sym("set!"), al_sym("rem"), int64_t{16})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("b"),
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
                            sexp(al_sym("+"), al_sym("ip"), sexp(al_sym("+"), al_sym("off"), al_sym("k")))
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("ks"), al_sym("k"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), al_sym("off"), al_sym("k")))
                  ),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ks"), int64_t{16})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_siv_tag_sw",
      sexp(
        sexp(al_sym("h"), al_sym("ptr")),
        sexp(al_sym("rk"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("plen"), al_sym("i64")),
        sexp(al_sym("out_tag"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("accb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("lblk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("acc"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("acc"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_siv_pv_buf",
          al_sym("acc"),
          al_sym("h"),
          al_sym("ap"),
          al_sym("alen")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_siv_pv_buf",
          al_sym("acc"),
          al_sym("h"),
          al_sym("pp"),
          al_sym("plen")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lblk"),
          int64_t{0},
          sexp(al_sym("shl"), al_sym("alen"), int64_t{3})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lblk"),
          int64_t{8},
          sexp(al_sym("shl"), al_sym("plen"), int64_t{3})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_siv_pv_buf",
          al_sym("acc"),
          al_sym("h"),
          sexp(al_sym("ptr->i64"), al_sym("lblk")),
          int64_t{16}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("accb"),
          int64_t{0},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{0}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("accb"),
          int64_t{8},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("acc"), int64_t{8}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_siv_rev16",
          sexp(al_sym("ptr->i64"), al_sym("accb")),
          al_sym("s")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("s"),
          int64_t{0},
          sexp(
            al_sym("xor"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{0}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("np")), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("s"),
          int64_t{8},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("xor"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("s"), int64_t{8})
              ),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("np")), int64_t{8})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("s"),
          int64_t{15},
          sexp(
            al_sym("trunc"),
            al_sym("i8"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("s"), int64_t{15})
              ),
              int64_t{127}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_aes_enc_sw",
          al_sym("rk"),
          int64_t{14},
          sexp(al_sym("ptr->i64"), al_sym("s")),
          sexp(al_sym("ptr->i64"), al_sym("out_tag"))
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("acc"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("accb"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("lblk"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("s"), int64_t{16})
      )
    )
  );
}

// local
[[nodiscard]] AlVal xa_air_rt_w1d_siv_drivers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_aes256_gcm_siv_sw_inner",
      sexp(sexp(al_sym("ctx"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("kp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{0})
          ),
          sexp(
            al_sym("np"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{8})
          ),
          sexp(
            al_sym("ap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{16})
          ),
          sexp(
            al_sym("alen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{24})
          ),
          sexp(
            al_sym("ip"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{32})
          ),
          sexp(
            al_sym("ilen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{40})
          ),
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{48})
          ),
          sexp(
            al_sym("tagp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{56})
          ),
          sexp(
            al_sym("isdec"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{64})
          ),
          sexp(al_sym("rk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{240})),
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("akey"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("ekey"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("h"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("ctr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("etag"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("bi"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
        ),
        sexp(al_sym("call-void"), "rt_w1d_aes256_expand_sw", al_sym("kp"), al_sym("rk")),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("ptr+"), al_sym("blk"), int64_t{4}),
          sexp(al_sym("i64->ptr"), al_sym("np")),
          int64_t{12}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("bi"), int64_t{6}),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("blk"),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("bi"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_aes_enc_sw",
            al_sym("rk"),
            int64_t{14},
            sexp(al_sym("ptr->i64"), al_sym("blk")),
            sexp(al_sym("ptr->i64"), al_sym("tmp"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("bi"), int64_t{2}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("akey"),
              sexp(al_sym("shl"), al_sym("bi"), int64_t{3}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ekey"),
              sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("bi"), int64_t{2}), int64_t{3}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_aes256_expand_sw",
          sexp(al_sym("ptr->i64"), al_sym("ekey")),
          al_sym("rk")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_siv_rev16",
          sexp(al_sym("ptr->i64"), al_sym("akey")),
          al_sym("h")
        ),
        sexp(al_sym("call-void"), "rt_w1d_siv_mulx_ghash", al_sym("h")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("h"),
          int64_t{0},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("h"), int64_t{0}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("h"),
          int64_t{8},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("h"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_w1d_siv_tag_sw",
              al_sym("h"),
              al_sym("rk"),
              al_sym("np"),
              al_sym("ap"),
              al_sym("alen"),
              al_sym("ip"),
              al_sym("ilen"),
              al_sym("etag")
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("tagp")),
              al_sym("etag"),
              int64_t{16}
            ),
            sexp(al_sym("memcpy"), al_sym("ctr"), al_sym("etag"), int64_t{16}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("ctr"),
              int64_t{15},
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("ctr"), int64_t{15})
                  ),
                  int64_t{128}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_siv_ctr_sw",
              al_sym("rk"),
              al_sym("ctr"),
              al_sym("ip"),
              al_sym("ilen"),
              al_sym("op")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memcpy"),
              al_sym("ctr"),
              sexp(al_sym("i64->ptr"), al_sym("tagp")),
              int64_t{16}
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("ctr"),
              int64_t{15},
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("ctr"), int64_t{15})
                  ),
                  int64_t{128}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_siv_ctr_sw",
              al_sym("rk"),
              al_sym("ctr"),
              al_sym("ip"),
              al_sym("ilen"),
              al_sym("op")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_siv_tag_sw",
              al_sym("h"),
              al_sym("rk"),
              al_sym("np"),
              al_sym("ap"),
              al_sym("alen"),
              al_sym("op"),
              al_sym("ilen"),
              al_sym("etag")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_aead_tag_eq",
                  sexp(al_sym("ptr->i64"), al_sym("etag")),
                  al_sym("tagp")
                ),
                int64_t{1}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ilen"), int64_t{0}),
                  sexp(
                    al_sym("memset"),
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    al_sym("ilen")
                  )
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rk"), int64_t{240}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("blk"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tmp"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("akey"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ekey"), int64_t{32}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("h"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ctr"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("etag"), int64_t{16}),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes256_gcm_siv_sw",
      sexp(sexp(al_sym("ctx"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes256_gcm_siv_sw_inner", al_sym("ctx"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aes_scrub_stack"),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes256_gcm_siv_run",
      sexp(
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("ilen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("tagp"), al_sym("i64")),
        sexp(al_sym("isdec"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("flags"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
          sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{80}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("np")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("ap")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("ip")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("ilen")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{48}, al_sym("op")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{56}, al_sym("tagp")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, al_sym("isdec")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, al_sym("flags")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_aead_aes256_gcm_siv_hw",
                  sexp(al_sym("ptr->i64"), al_sym("ctx"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("r"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("r"))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w1d_aes256_gcm_siv_sw", al_sym("ctx")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_siv_seal",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pt")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{32}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{12}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">"), al_sym("plen"), int64_t{68719476736LL}),
              sexp(al_sym(">"), al_sym("alen"), int64_t{68719476736LL})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("plen")), int64_t{4})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("plen"), int64_t{16}))
              ),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("call"),
              "rt_w1d_aes256_gcm_siv_run",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                int64_t{16}
              ),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                int64_t{16}
              ),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("alen"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pt")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("plen"),
              al_sym("op"),
              sexp(al_sym("+"), al_sym("op"), al_sym("plen")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_siv_open",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ct")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{32}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{12}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("clen0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("clen0"), int64_t{16}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("clen"), al_sym("i64"), sexp(al_sym("-"), al_sym("clen0"), int64_t{16}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("clen"), int64_t{68719476736LL}),
                sexp(al_sym(">"), al_sym("alen"), int64_t{68719476736LL})
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("clen")), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("clen"))),
                sexp(
                  al_sym("cp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ct")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("ok"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_aes256_gcm_siv_run",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("alen"),
                    al_sym("cp"),
                    al_sym("clen"),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("cp"), al_sym("clen")),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
                sexp(al_sym("ret"), al_sym("out")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      )
    )
  );
}

/// Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_hdr",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(al_sym("ret"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sslot_hdr")))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_lock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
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
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_unlock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_slot_wlock",
      sexp(sexp(al_sym("sp"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{112})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("s"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    al_sym("sp"),
                    int64_t{112},
                    al_sym("s"),
                    sexp(al_sym("+"), al_sym("s"), int64_t{1})
                  ),
                  sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), al_sym("s")))
                )
              )
            ),
            sexp(al_sym("spin-hint"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_slot_wunlock",
      sexp(sexp(al_sym("sp"), al_sym("ptr")), sexp(al_sym("s"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            al_sym("sp"),
            int64_t{112},
            sexp(al_sym("+"), al_sym("s"), int64_t{2})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_table",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
          ),
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("hdr"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("tbl"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_pal_mmap_anon", int64_t{524288})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), int64_t{524288}, int64_t{16}),
          sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), int64_t{524288}, int64_t{18}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("hdr"), int64_t{16}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("hdr"), int64_t{24}, int64_t{0}),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("hdr"), int64_t{8}, al_sym("m")),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_alloc_copy",
      sexp(sexp(al_sym("src"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w1d_sslot_lock"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
          ),
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_sslot_table")),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("hdr"), int64_t{24})
          ),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("h"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), int64_t{4096}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("idx"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cur"), al_sym("k")), int64_t{4095})
                ),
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
                  al_sym("=="),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("seq"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1d_sslot_slot_wlock", al_sym("sp"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("g"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("hdr"), int64_t{16})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("hdr"),
                        int64_t{16},
                        sexp(al_sym("+"), al_sym("g"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("hdr"),
                        int64_t{24},
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), int64_t{4095})
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("n")),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                        sexp(al_sym("i64->ptr"), al_sym("src")),
                        al_sym("n")
                      ),
                      sexp(al_sym("store-rel"), al_sym("i64"), al_sym("sp"), int64_t{0}, al_sym("g")),
                      sexp(al_sym("call-void"), "rt_w1d_sslot_slot_wunlock", al_sym("sp"), al_sym("seq")),
                      sexp(
                        al_sym("set!"),
                        al_sym("h"),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("g"), int64_t{12}), al_sym("idx"))
                      ),
                      sexp(al_sym("set!"), al_sym("k"), int64_t{4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1d_sslot_slot_wunlock", al_sym("sp"), al_sym("seq")),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_sslot_unlock"),
        sexp(al_sym("ret"), al_sym("h"))
      )
    )
  );
}

/// Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_read() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_meta_len",
      sexp(sexp(al_sym("h"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("h"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{4095})),
          sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h"), int64_t{12}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("idx"), int64_t{4096}),
            sexp(al_sym("<="), al_sym("gen"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tbl"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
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
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    al_sym("gen")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("n"), int64_t{1}),
                        sexp(al_sym("<="), al_sym("n"), int64_t{96})
                      ),
                      sexp(al_sym("ret"), al_sym("n"))
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                      al_sym("gen")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ln"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym(">="), al_sym("ln"), int64_t{1}),
                          sexp(al_sym("<="), al_sym("ln"), int64_t{96})
                        ),
                        sexp(al_sym("ret"), al_sym("ln"))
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
                          al_sym("s1"),
                          al_sym("i64"),
                          sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{112})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("s1"), int64_t{1}), int64_t{0}),
                        sexp(al_sym("progn"), sexp(al_sym("spin-hint")), sexp(al_sym("continue")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{-1})),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                            al_sym("gen")
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("ln"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym(">="), al_sym("ln"), int64_t{1}),
                                sexp(al_sym("<="), al_sym("ln"), int64_t{96})
                              ),
                              sexp(al_sym("set!"), al_sym("n"), al_sym("ln"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("impl"),
                          sexp(al_sym("x86-64"), sexp(al_sym("progn"))),
                          sexp(al_sym("portable"), sexp(al_sym("fence")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{112}),
                            al_sym("s1")
                          ),
                          sexp(al_sym("ret"), al_sym("n"))
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_read",
      sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("dst"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("h"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{4095})),
          sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h"), int64_t{12}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("idx"), int64_t{4096}),
            sexp(al_sym("<="), al_sym("gen"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tbl"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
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
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    al_sym("gen")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("n"), int64_t{1}),
                        sexp(al_sym("<="), al_sym("n"), int64_t{96})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("memcpy"),
                          al_sym("dst"),
                          sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                          al_sym("n")
                        ),
                        sexp(al_sym("ret"), al_sym("n"))
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                      al_sym("gen")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ln"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym(">="), al_sym("ln"), int64_t{1}),
                          sexp(al_sym("<="), al_sym("ln"), int64_t{96})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("memcpy"),
                            al_sym("dst"),
                            sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                            al_sym("ln")
                          ),
                          sexp(al_sym("ret"), al_sym("ln"))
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
                          al_sym("s1"),
                          al_sym("i64"),
                          sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{112})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("s1"), int64_t{1}), int64_t{0}),
                        sexp(al_sym("progn"), sexp(al_sym("spin-hint")), sexp(al_sym("continue")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{-1})),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                            al_sym("gen")
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("ln"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym(">="), al_sym("ln"), int64_t{1}),
                                sexp(al_sym("<="), al_sym("ln"), int64_t{96})
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("memcpy"),
                                  al_sym("dst"),
                                  sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                                  al_sym("ln")
                                ),
                                sexp(al_sym("set!"), al_sym("n"), al_sym("ln"))
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("impl"),
                          sexp(al_sym("x86-64"), sexp(al_sym("progn"))),
                          sexp(al_sym("portable"), sexp(al_sym("fence")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{112}),
                            al_sym("s1")
                          ),
                          sexp(al_sym("ret"), al_sym("n"))
                        ),
                        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("dst"), int64_t{96})
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_borrow",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("want"), al_sym("i64")),
        sexp(al_sym("kbuf"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("h"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr")),
              int64_t{8}
            )
          ),
          sexp(al_sym("mc"), al_sym("i64"), int64_t{0})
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
          sexp(al_sym("=="), al_sym("mc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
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
                        al_sym("tbl"),
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{4095}), int64_t{7})
                      )
                    )
                  ),
                  sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h"), int64_t{12}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("gen"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                      al_sym("gen")
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8}),
                      al_sym("want")
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("sp")), int64_t{16})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("kbuf")),
          al_sym("want")
        ),
        sexp(al_sym("ret"), sexp(al_sym("ptr->i64"), al_sym("kbuf")))
      ),
      sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_hmac_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_hmac_raw",
      sexp(
        sexp(al_sym("alg"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("klen"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_hmac_sha256_raw",
            al_sym("kp"),
            al_sym("klen"),
            al_sym("mp"),
            al_sym("mlen"),
            al_sym("op")
          ),
          sexp(al_sym("ret"), int64_t{32})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("alg"), int64_t{2}),
              int64_t{48},
              int64_t{64}
            )
          ),
          sexp(al_sym("kblk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("ipad"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("opad"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("inner"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
          sexp(al_sym("obuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{192})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("memset"),
          al_sym("kblk"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          int64_t{128}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("klen"), int64_t{128}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha512_raw",
            al_sym("kp"),
            al_sym("klen"),
            sexp(al_sym("ptr->i64"), al_sym("kblk")),
            al_sym("olen")
          ),
          sexp(
            al_sym("memcpy"),
            al_sym("kblk"),
            sexp(al_sym("i64->ptr"), al_sym("kp")),
            al_sym("klen")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{128}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("kblk"), al_sym("i"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("ipad"),
              al_sym("i"),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("xor"), al_sym("b"), int64_t{54}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("opad"),
              al_sym("i"),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("xor"), al_sym("b"), int64_t{92}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ilen"), al_sym("i64"), sexp(al_sym("+"), int64_t{128}, al_sym("mlen"))),
            sexp(
              al_sym("ibuf"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("ilen"), int64_t{512}),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512})),
                sexp(
                  al_sym("call"),
                  "rt_pal_mmap_anon",
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("ilen"), int64_t{4095}), int64_t{-4096})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("ibuf"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ibuf"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kblk"), int64_t{128}),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ipad"), int64_t{128}),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("opad"), int64_t{128}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("ibuf")),
            al_sym("ipad"),
            int64_t{128}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("mlen"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ibuf"), int64_t{128})),
              sexp(al_sym("i64->ptr"), al_sym("mp")),
              al_sym("mlen")
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha512_raw",
            al_sym("ibuf"),
            al_sym("ilen"),
            sexp(al_sym("ptr->i64"), al_sym("inner")),
            al_sym("olen")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_aead_zero_buf",
            sexp(al_sym("i64->ptr"), al_sym("ibuf")),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("ilen"), int64_t{7}), int64_t{-8})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ilen"), int64_t{512}),
            sexp(
              al_sym("call"),
              "rt_pal_munmap",
              al_sym("ibuf"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("ilen"), int64_t{4095}), int64_t{-4096})
            )
          )
        ),
        sexp(al_sym("memcpy"), al_sym("obuf"), al_sym("opad"), int64_t{128}),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("ptr+"), al_sym("obuf"), int64_t{128}),
          al_sym("inner"),
          al_sym("olen")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sha512_raw",
          sexp(al_sym("ptr->i64"), al_sym("obuf")),
          sexp(al_sym("+"), int64_t{128}, al_sym("olen")),
          al_sym("op"),
          al_sym("olen")
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kblk"), int64_t{128}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ipad"), int64_t{128}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("opad"), int64_t{128}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("inner"), int64_t{64}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("obuf"), int64_t{192}),
        sexp(al_sym("ret"), al_sym("olen"))
      )
    )
  );
}

// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_from_bytes",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("n"), int64_t{1}),
              sexp(al_sym(">"), al_sym("n"), int64_t{96})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_alloc_copy",
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16}),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("h"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("h"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_from_ffi",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{1}),
            sexp(al_sym(">"), al_sym("n"), int64_t{96})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_sslot_alloc_copy", al_sym("p"), al_sym("n"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("h"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_random",
      sexp(sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("n"), int64_t{1}),
              sexp(al_sym(">"), al_sym("n"), int64_t{96})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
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
                      sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("off")),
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
                    sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("buf"), int64_t{96}),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("got")))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_alloc_copy",
                    sexp(al_sym("ptr->i64"), al_sym("buf")),
                    al_sym("n")
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("buf"), int64_t{96}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("h"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("h"), int64_t{3}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_len",
      sexp(sexp(al_sym("hv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_meta_len",
                sexp(al_sym("sar"), al_sym("wh"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("n"), int64_t{1}),
              sexp(al_sym(">"), al_sym("n"), int64_t{96})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_live_p",
      sexp(sexp(al_sym("hv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("call"),
              "rt_w1d_sslot_meta_len",
              sexp(al_sym("sar"), al_sym("wh"), int64_t{3})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("true"))),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_slice",
      sexp(
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0})
            )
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
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
            sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_read",
                sexp(al_sym("sar"), al_sym("wh"), int64_t{3}),
                al_sym("tmp")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("sn"), int64_t{1}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("n"), int64_t{1}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">"), al_sym("off"), al_sym("sn")),
                    sexp(al_sym(">"), al_sym("n"), sexp(al_sym("-"), al_sym("sn"), al_sym("off")))
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tmp"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nh"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_alloc_copy",
                  sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("tmp")), al_sym("off")),
                  al_sym("n")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tmp"), int64_t{96}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("nh"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_concat",
      sexp(sexp(al_sym("h1v"), al_sym("val")), sexp(al_sym("h2v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h1v"))),
          sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h2v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{0})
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
            sexp(al_sym("b1"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(al_sym("b2"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(
              al_sym("n1"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_read",
                sexp(al_sym("sar"), al_sym("w1"), int64_t{3}),
                al_sym("b1")
              )
            ),
            sexp(
              al_sym("n2"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_read",
                sexp(al_sym("sar"), al_sym("w2"), int64_t{3}),
                al_sym("b2")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("n1"), int64_t{1}),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("n2"), int64_t{1}),
                sexp(al_sym(">"), sexp(al_sym("+"), al_sym("n1"), al_sym("n2")), int64_t{96})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b1"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b2"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("ptr+"), al_sym("b1"), al_sym("n1")),
            al_sym("b2"),
            al_sym("n2")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nh"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_alloc_copy",
                  sexp(al_sym("ptr->i64"), al_sym("b1")),
                  sexp(al_sym("+"), al_sym("n1"), al_sym("n2"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b1"), int64_t{96}),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b2"), int64_t{96}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("nh"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_wipe",
      sexp(sexp(al_sym("hv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{4095})),
            sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h"), int64_t{12})),
            sexp(al_sym("wiped"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("h"), int64_t{0}),
              sexp(al_sym("<"), al_sym("idx"), int64_t{4096}),
              sexp(al_sym(">"), al_sym("gen"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
                ),
                sexp(
                  al_sym("tbl"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("idx"), int64_t{7}))
                      )
                    ),
                    sexp(
                      al_sym("seq"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1d_sslot_slot_wlock", al_sym("sp"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                      al_sym("gen")
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_aead_zero_buf",
                        sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                        int64_t{96}
                      ),
                      sexp(al_sym("store-rel"), al_sym("i64"), al_sym("sp"), int64_t{8}, int64_t{0}),
                      sexp(al_sym("store-rel"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{0}),
                      sexp(al_sym("fence")),
                      sexp(al_sym("set!"), al_sym("wiped"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_sslot_slot_wunlock", al_sym("sp"), al_sym("seq"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ctbl"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{32})
                  ),
                  sexp(
                    al_sym("smask"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{40})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ctbl"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("smask"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("sh"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("sh"), int64_t{16}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), al_sym("smask"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh"))),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("sbase"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("ctbl"), sexp(al_sym("shl"), al_sym("sh"), int64_t{15}))
                            ),
                            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("k"), int64_t{16}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("ep"),
                                  al_sym("ptr"),
                                  sexp(
                                    al_sym("i64->ptr"),
                                    sexp(al_sym("+"), al_sym("sbase"), sexp(al_sym("shl"), al_sym("k"), int64_t{11}))
                                  )
                                )
                              ),
                              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_lock", al_sym("ep")),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0}),
                                  al_sym("h")
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ep"), int64_t{0}, int64_t{0}),
                                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ep"), int64_t{16}, int64_t{0}),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{32}),
                                      int64_t{0}
                                    ),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_zero", al_sym("ep"))
                                  )
                                )
                              ),
                              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("ep"))
                            ),
                            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{1}))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("wiped"), int64_t{1}),
            sexp(al_sym("ret"), sexp(al_sym("true"))),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    )
  );
}

/// Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_gcm_sync() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_shard",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("ret"),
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
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_mark_shard",
      sexp(sexp(al_sym("sh"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
          ),
          sexp(al_sym("bit"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("sh")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{40}),
              al_sym("bit")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("wasm32"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("hdr"),
              int64_t{40},
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("hdr"), int64_t{40}),
                al_sym("bit")
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{40})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), al_sym("bit")), int64_t{0}),
                  sexp(al_sym("break"))
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    al_sym("hdr"),
                    int64_t{40},
                    al_sym("cur"),
                    sexp(al_sym("or"), al_sym("cur"), al_sym("bit"))
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("ok"),
                    sexp(al_sym("progn"), sexp(al_sym("fence")), sexp(al_sym("break")))
                  )
                )
              ),
              sexp(al_sym("spin-hint"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_ent_lock",
      sexp(sexp(al_sym("e"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(al_sym("cas"), al_sym("i64"), al_sym("e"), int64_t{56}, int64_t{0}, int64_t{1}),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
            ),
            sexp(al_sym("spin-hint"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_ent_unlock",
      sexp(sexp(al_sym("e"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{56}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_ent_zero",
      sexp(sexp(al_sym("e"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("e"), int64_t{56}),
      sexp(
        al_sym("call-void"),
        "rt_w1d_aead_zero_buf",
        sexp(al_sym("ptr+"), al_sym("e"), int64_t{64}),
        int64_t{1984}
      ),
      sexp(al_sym("fence"))
    )
  );
}

/// Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_gcm_cache() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_gcm_has_cache",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("x86-64"), sexp(al_sym("ret"), int64_t{1})),
        sexp(al_sym("aarch64"), sexp(al_sym("ret"), int64_t{1})),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_zero_bytes",
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("n8"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-8})),
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("p")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n8"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("p"), al_sym("n8"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("n8"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("store-rel"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("i"))),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("fence"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_gcm_table",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_w1d_sslot_hdr"))
          ),
          sexp(
            al_sym("ctbl"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hdr"), int64_t{32})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ctbl"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("ctbl"))
        ),
        sexp(al_sym("call-void"), "rt_w1d_sslot_lock"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c2"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("hdr"), int64_t{32})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("c2"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sslot_unlock"),
              sexp(al_sym("ret"), al_sym("c2"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon", int64_t{524288})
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
                sexp(al_sym("call-void"), "rt_w1d_sslot_unlock"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), int64_t{524288}, int64_t{16}),
            sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), int64_t{524288}, int64_t{18}),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("hdr"), int64_t{32}, al_sym("m")),
            sexp(al_sym("call-void"), "rt_w1d_sslot_unlock"),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_gcm_release",
      sexp(sexp(al_sym("ep"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ep"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("e"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ep")))),
        sexp(al_sym("call-void"), "rt_w1d_sslot_ent_lock", al_sym("e")),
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
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{0}),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("u"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_zero", al_sym("e"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{16}, int64_t{2})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e"))
      )
    )
  );
}

/// Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_gcm_acq() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_gcm_acquire",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("alg"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("kbuf"), al_sym("ptr")),
        sexp(al_sym("info"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("h"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("wantk"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
                sexp(al_sym("=="), al_sym("alg"), int64_t{5})
              ),
              int64_t{16},
              int64_t{32}
            )
          ),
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
          sexp(al_sym("hasc"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("x86-64"), sexp(al_sym("set!"), al_sym("hasc"), int64_t{1})),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("alg"), int64_t{5}),
              sexp(al_sym("set!"), al_sym("hasc"), int64_t{1})
            )
          ),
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
              sexp(al_sym("!="), al_sym("hasc"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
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
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("h"), al_sym("alg")), al_sym("k")),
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
                                al_sym("alg")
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
                                sexp(al_sym("ret"), al_sym("wantk"))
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
                                      al_sym("alg")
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
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{16}),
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
                                    sexp(al_sym("ret"), al_sym("wantk"))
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
                        al_sym("wantk")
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
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("h"), al_sym("alg")), al_sym("k")),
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
                                    sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("kbuf"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("=="), al_sym("got"), al_sym("wantk")),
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
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{8}, al_sym("alg")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{24}, al_sym("fl")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("e"), int64_t{32}, int64_t{1}),
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{16}, int64_t{1}),
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{0}, al_sym("h")),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{1}),
                                    sexp(al_sym("ret"), al_sym("wantk"))
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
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
                al_sym("got"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("kbuf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("got"), al_sym("wantk")),
              sexp(al_sym("ret"), al_sym("wantk")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        )
      )
    )
  );
}

/// Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_aead() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_aead_exec",
      sexp(
        sexp(al_sym("alg"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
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
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
            sexp(al_sym("=="), al_sym("alg"), int64_t{2})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
              sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_gcm_acquire",
                  al_sym("h"),
                  al_sym("alg"),
                  al_sym("fl"),
                  al_sym("kbuf"),
                  al_sym("info")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("klen"), int64_t{0}),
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
                sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{0},
                sexp(al_sym("ptr->i64"), al_sym("kbuf"))
              ),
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
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ok"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
                        sexp(al_sym("call"), "rt_aead_aes128_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx"))),
                        sexp(al_sym("call"), "rt_aead_aes256_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
                      ),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_aes_gcm_sw",
                        al_sym("ctx"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
                          int64_t{10},
                          int64_t{14}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("mc"), al_sym("i64"), int64_t{0})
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
                  sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_release", al_sym("cep"), al_sym("cmode"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{32})
                ),
                sexp(al_sym("ret"), al_sym("ok"))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("kp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_sslot_borrow", al_sym("h"), int64_t{32}, al_sym("kbuf"))
            ),
            sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kp"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("alg"), int64_t{3}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("otk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
                sexp(al_sym("tried"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags"), int64_t{68}),
                  int64_t{0}
                ),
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
                    al_sym("set!"),
                    al_sym("ok"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_cc_aead_hw",
                      al_sym("ctx"),
                      al_sym("ip"),
                      al_sym("plen"),
                      al_sym("op"),
                      al_sym("isdec")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("tried"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_chacha20_block_sw",
                  al_sym("kp"),
                  al_sym("np"),
                  int64_t{0},
                  al_sym("otk")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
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
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("otk"), int64_t{64})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("ok"),
              sexp(
                al_sym("call"),
                "rt_w1d_aes256_gcm_siv_run",
                al_sym("kp"),
                al_sym("np"),
                al_sym("ap"),
                al_sym("alen"),
                al_sym("ip"),
                al_sym("plen"),
                al_sym("op"),
                al_sym("tagp"),
                al_sym("isdec")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kp"), sexp(al_sym("ptr->i64"), al_sym("kbuf"))),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{32})
          ),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_aead_seal",
      sexp(
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pt")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{4})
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
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
                int64_t{8}
              ),
              int64_t{12}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("alen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("plen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("plen"), int64_t{68719476704LL}),
                sexp(al_sym(">"), al_sym("alen"), int64_t{68719476736LL})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("plen")), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("plen"), int64_t{16}))
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_aead_exec",
                    al_sym("alg"),
                    al_sym("h"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("alen"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pt")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("plen"),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("op"), al_sym("plen")),
                    int64_t{0}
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
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_aead_open",
      sexp(
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ct")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{4})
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
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
                int64_t{8}
              ),
              int64_t{12}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("alen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("clen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("clen0"), int64_t{16}),
                sexp(al_sym(">"), al_sym("alen"), int64_t{68719476736LL}),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("-"), al_sym("clen0"), int64_t{16}),
                  int64_t{68719476704LL}
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("+"), al_sym("alen"), sexp(al_sym("-"), al_sym("clen0"), int64_t{16})),
                    int64_t{4}
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("clen"), al_sym("i64"), sexp(al_sym("-"), al_sym("clen0"), int64_t{16})),
                sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("clen"))),
                sexp(
                  al_sym("cp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ct")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_aead_exec",
                    al_sym("alg"),
                    al_sym("h"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("alen"),
                    al_sym("cp"),
                    al_sym("clen"),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("cp"), al_sym("clen")),
                    int64_t{1}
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
                sexp(al_sym("ret"), al_sym("out")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      )
    )
  );
}

/// Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_aead_into() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_aead_into",
      sexp(
        sexp(al_sym("affine"), al_sym("i64")),
        sexp(al_sym("isdec"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("slenv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dst"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wsl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("slenv"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad")))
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
              sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wa0"), al_sym("wh")), al_sym("wsl")),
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
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("slen"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wsl"), int64_t{3})),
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
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{4})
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
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
                int64_t{8}
              ),
              int64_t{12}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("slen"), int64_t{0}),
              sexp(al_sym(">"), al_sym("slen"), al_sym("srclen"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("isdec"), int64_t{1}),
              sexp(al_sym("<"), al_sym("slen"), int64_t{16})
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("plen"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
                  al_sym("slen"),
                  sexp(al_sym("-"), al_sym("slen"), int64_t{16})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym(">"), al_sym("plen"), int64_t{68719476704LL}),
                sexp(al_sym(">"), al_sym("alen"), int64_t{68719476736LL})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), sexp(al_sym("+"), al_sym("plen"), int64_t{16}), al_sym("dlen")),
                sexp(al_sym("tailcall"), "rt_prim_oob_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("plen"), al_sym("dlen")),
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
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      int64_t{1},
                      sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("plen")), int64_t{4})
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
                    al_sym("ip"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{11})
                  ),
                  sexp(
                    al_sym("op"),
                    al_sym("i64"),
                    sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{11})
                  ),
                  sexp(
                    al_sym("tagp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
                      sexp(al_sym("+"), al_sym("op"), al_sym("plen")),
                      sexp(al_sym("+"), al_sym("ip"), al_sym("plen"))
                    )
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_sslot_aead_exec",
                      al_sym("alg"),
                      al_sym("h"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                        int64_t{16}
                      ),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                        int64_t{16}
                      ),
                      al_sym("alen"),
                      al_sym("ip"),
                      al_sym("plen"),
                      al_sym("op"),
                      al_sym("tagp"),
                      al_sym("isdec")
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
                  sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("res"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{1}),
                  sexp(al_sym("ret"), al_sym("res"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("alg"), int64_t{3})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sslot_zero_bytes",
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    al_sym("plen")
                  )
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_aead_seal_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("alg"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("slen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        int64_t{0},
        int64_t{0},
        al_sym("dst"),
        al_sym("alg"),
        al_sym("h"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("src"),
        al_sym("slen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_secret_slot_aead_seal_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("alg"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("slen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        int64_t{1},
        int64_t{0},
        al_sym("dst"),
        al_sym("alg"),
        al_sym("h"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("src"),
        al_sym("slen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_aead_open_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("alg"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("slen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        int64_t{0},
        int64_t{1},
        al_sym("dst"),
        al_sym("alg"),
        al_sym("h"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("src"),
        al_sym("slen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_secret_slot_aead_open_into",
      sexp(
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("alg"), al_sym("val")),
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("slen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        int64_t{1},
        int64_t{1},
        al_sym("dst"),
        al_sym("alg"),
        al_sym("h"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("src"),
        al_sym("slen")
      )
    )
  );
}

/// Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_tls13_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_tls13_kdf",
      sexp(
        sexp(al_sym("halg"), al_sym("i64")),
        sexp(al_sym("sec"), al_sym("ptr")),
        sexp(al_sym("hl"), al_sym("i64")),
        sexp(al_sym("kl"), al_sym("i64")),
        sexp(al_sym("kout"), al_sym("ptr")),
        sexp(al_sym("ivout"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("obuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{1},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("kl"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{9})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{3},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{116})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{108})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{5},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{115})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{6},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{49})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{7},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{51})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{32})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{9},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{107})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{10},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{11},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{121})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{13},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
        ),
        sexp(
          al_sym("call"),
          "rt_w1d_sslot_hmac_raw",
          al_sym("halg"),
          sexp(al_sym("ptr->i64"), al_sym("sec")),
          al_sym("hl"),
          sexp(al_sym("ptr->i64"), al_sym("mbuf")),
          int64_t{14},
          sexp(al_sym("ptr->i64"), al_sym("obuf"))
        ),
        sexp(al_sym("memcpy"), al_sym("kout"), al_sym("obuf"), al_sym("kl")),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{1},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{12})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{8})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{9},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{105})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{10},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{118})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{11},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mbuf"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
        ),
        sexp(
          al_sym("call"),
          "rt_w1d_sslot_hmac_raw",
          al_sym("halg"),
          sexp(al_sym("ptr->i64"), al_sym("sec")),
          al_sym("hl"),
          sexp(al_sym("ptr->i64"), al_sym("mbuf")),
          int64_t{13},
          sexp(al_sym("ptr->i64"), al_sym("obuf"))
        ),
        sexp(al_sym("memcpy"), al_sym("ivout"), al_sym("obuf"), int64_t{12}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("mbuf"), int64_t{16}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("obuf"), int64_t{64})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_tls13_acquire",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("dir"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("sbuf"), al_sym("ptr")),
        sexp(al_sym("ivout"), al_sym("ptr")),
        sexp(al_sym("kbuf"), al_sym("ptr")),
        sexp(al_sym("info"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{2}),
              int64_t{48},
              int64_t{32}
            )
          ),
          sexp(al_sym("wantp"), al_sym("i64"), sexp(al_sym("shl"), al_sym("hl"), int64_t{1})),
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
            al_sym("calg"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dir"), int64_t{0}),
                int64_t{10},
                int64_t{20}
              ),
              al_sym("suite")
            )
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dir"), int64_t{0}),
              int64_t{0},
              al_sym("hl")
            )
          ),
          sexp(
            al_sym("gcm_hw"),
            al_sym("i64"),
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
                  sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_sslot_gcm_has_cache"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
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
            al_sym("!="),
            sexp(al_sym("call"), "rt_w1d_sslot_meta_len", al_sym("h")),
            al_sym("wantp")
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let*"),
          sexp(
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
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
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
              ),
              sexp(al_sym("ctbl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_sslot_gcm_table"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ctbl"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_sslot_shard")),
                  sexp(
                    al_sym("sbase"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("ctbl"), sexp(al_sym("shl"), al_sym("sh"), int64_t{15}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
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
                            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), al_sym("k")), int64_t{15}),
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
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{16}),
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
                              sexp(
                                al_sym("memcpy"),
                                al_sym("ivout"),
                                sexp(al_sym("ptr+"), al_sym("e"), int64_t{40}),
                                int64_t{12}
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{0}),
                                sexp(
                                  al_sym("memcpy"),
                                  al_sym("kbuf"),
                                  sexp(al_sym("ptr+"), al_sym("e"), int64_t{64}),
                                  al_sym("kl")
                                )
                              ),
                              sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{2}),
                              sexp(al_sym("ret"), al_sym("hl"))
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
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("call-void"), "rt_w1d_sslot_mark_shard", al_sym("sh")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("pass"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("full"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("pass"), int64_t{2}),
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
                                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), al_sym("k")), int64_t{15}),
                                int64_t{11}
                              )
                            )
                          ),
                          sexp(al_sym("e"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ep"))),
                          sexp(
                            al_sym("eh0"),
                            al_sym("i64"),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("e"), int64_t{32}),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("!="), al_sym("pass"), int64_t{0}),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("eh0"), int64_t{0}),
                                sexp(al_sym("!="), al_sym("eh0"), al_sym("h"))
                              )
                            )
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
                                    sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("full"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("=="), al_sym("got"), al_sym("wantp")),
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
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{16}, int64_t{1}),
                                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("e"), int64_t{0}, al_sym("h")),
                                    sexp(
                                      al_sym("memcpy"),
                                      al_sym("sbuf"),
                                      sexp(al_sym("ptr+"), al_sym("full"), al_sym("soff")),
                                      al_sym("hl")
                                    ),
                                    sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("full"), int64_t{96}),
                                    sexp(al_sym("call-void"), "rt_w1d_sslot_ent_unlock", al_sym("e")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{0}, al_sym("ep")),
                                    sexp(al_sym("store"), al_sym("i64"), al_sym("info"), int64_t{8}, int64_t{1}),
                                    sexp(al_sym("ret"), al_sym("hl"))
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("full"), int64_t{96}),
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
                    ),
                    sexp(al_sym("set!"), al_sym("pass"), sexp(al_sym("+"), al_sym("pass"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("full"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
                sexp(
                  al_sym("got"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("full"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("got"), al_sym("wantp")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("memcpy"),
                    al_sym("sbuf"),
                    sexp(al_sym("ptr+"), al_sym("full"), al_sym("soff")),
                    al_sym("hl")
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("full"), int64_t{96}),
                  sexp(al_sym("ret"), al_sym("hl"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("full"), int64_t{96}),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_tls13_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sslot_tls13_exec",
      sexp(
        sexp(al_sym("suite"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("dir"), al_sym("i64")),
        sexp(al_sym("seq"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("plen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("tagp"), al_sym("i64")),
        sexp(al_sym("isdec"), al_sym("i64")),
        sexp(al_sym("tail_ict"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hl"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{2}),
              int64_t{48},
              int64_t{32}
            )
          ),
          sexp(
            al_sym("halg"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("suite"), int64_t{2}),
              int64_t{2},
              int64_t{1}
            )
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
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
          sexp(
            al_sym("gcm_hw"),
            al_sym("i64"),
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
                  sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_sslot_gcm_has_cache"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(al_sym("ivbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("nonce"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_sslot_tls13_acquire",
              al_sym("h"),
              al_sym("suite"),
              al_sym("dir"),
              al_sym("fl"),
              al_sym("sbuf"),
              al_sym("ivbuf"),
              al_sym("kbuf"),
              al_sym("info")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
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
            sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sslot_tls13_kdf",
                al_sym("halg"),
                al_sym("sbuf"),
                al_sym("hl"),
                al_sym("kl"),
                al_sym("kbuf"),
                al_sym("ivbuf")
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("sbuf"), int64_t{48}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmode"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("ce"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cep")))),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("ptr+"), al_sym("ce"), int64_t{40}),
                    al_sym("ivbuf"),
                    int64_t{12}
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("ptr+"), al_sym("ce"), int64_t{64}),
                      al_sym("kbuf"),
                      al_sym("kl")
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
            int64_t{0},
            sexp(al_sym("load"), al_sym("i32"), al_sym("ivbuf"), int64_t{0})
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
                  sexp(al_sym("load"), al_sym("i32"), al_sym("ivbuf"), int64_t{4})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("bswap32"),
                    sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("shr"), al_sym("seq"), int64_t{32}))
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
                  sexp(al_sym("load"), al_sym("i32"), al_sym("ivbuf"), int64_t{8})
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("seq")))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("e_ip"), al_sym("i64"), al_sym("ip")),
              sexp(al_sym("e_plen"), al_sym("i64"), al_sym("plen")),
              sexp(al_sym("e_tail"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tail_ict"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{1}),
                sexp(al_sym("set!"), al_sym("e_tail"), al_sym("tail_ict")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("op")),
                      sexp(al_sym("i64->ptr"), al_sym("ip")),
                      al_sym("plen")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("plen"))),
                    int64_t{0},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(al_sym("and"), al_sym("tail_ict"), int64_t{255})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("e_ip"), al_sym("op")),
                  sexp(al_sym("set!"), al_sym("e_plen"), sexp(al_sym("+"), al_sym("plen"), int64_t{1}))
                )
              )
            ),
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
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{0},
                  sexp(al_sym("ptr->i64"), al_sym("kbuf"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{8},
                  sexp(al_sym("ptr->i64"), al_sym("nonce"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("ap")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("e_ip")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("e_plen")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{48}, al_sym("op")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{56}, al_sym("tagp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, al_sym("isdec")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, al_sym("fl")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, int64_t{12}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{88},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{1}),
                    al_sym("cep"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{96},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{1}),
                    al_sym("cmode"),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, al_sym("e_tail")),
                sexp(
                  al_sym("set!"),
                  al_sym("ok"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_aes_gcm_dispatch",
                    al_sym("ctx"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("suite"), int64_t{1}),
                      int64_t{10},
                      int64_t{14}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("kp"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("kbuf"))),
                  sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("nonce"))),
                  sexp(al_sym("otk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
                  sexp(al_sym("tried"), al_sym("i64"), int64_t{0})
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
                      al_sym("set!"),
                      al_sym("ok"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_cc_aead_hw",
                        al_sym("ctx"),
                        al_sym("e_ip"),
                        al_sym("e_plen"),
                        al_sym("op"),
                        al_sym("isdec")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("tried"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_chacha20_block_sw",
                    al_sym("kp"),
                    al_sym("np"),
                    int64_t{0},
                    al_sym("otk")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("e_plen"), int64_t{0}),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_chacha20_xor_sw",
                          al_sym("kp"),
                          al_sym("np"),
                          int64_t{1},
                          al_sym("e_ip"),
                          al_sym("e_plen"),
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
                        al_sym("e_plen"),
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
                        al_sym("e_ip"),
                        al_sym("e_plen"),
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
                            sexp(al_sym(">"), al_sym("e_plen"), int64_t{0}),
                            sexp(
                              al_sym("call-void"),
                              "rt_w1d_chacha20_xor_sw",
                              al_sym("kp"),
                              al_sym("np"),
                              int64_t{1},
                              al_sym("e_ip"),
                              al_sym("e_plen"),
                              al_sym("op")
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("ok"), int64_t{1})
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tag"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tried"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("otk"), int64_t{64})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cep"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_release", al_sym("cep"), al_sym("cmode"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
              sexp(al_sym("=="), al_sym("gcm_hw"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{32})
          ),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ivbuf"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("nonce"), int64_t{16}),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_tls13_seal",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("seqv"), al_sym("val")),
        sexp(al_sym("ictv"), al_sym("val")),
        sexp(al_sym("body"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("seqv"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ictv"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("body")))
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
                sexp(al_sym("or"), al_sym("wq"), al_sym("wi"))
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
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("suite"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("seq"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wq"), int64_t{3})),
            sexp(al_sym("ict"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("suite"), int64_t{1}),
              sexp(al_sym(">"), al_sym("suite"), int64_t{3}),
              sexp(al_sym("<"), al_sym("seq"), int64_t{0}),
              sexp(al_sym("<"), al_sym("ict"), int64_t{0}),
              sexp(al_sym(">"), al_sym("ict"), int64_t{255}),
              sexp(al_sym(">"), al_sym("plen"), int64_t{16384})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("plen"), int64_t{6}), int64_t{4})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("plen"), int64_t{22}))
              ),
              sexp(
                al_sym("bp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("body")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("wlen"), al_sym("i64"), sexp(al_sym("+"), al_sym("plen"), int64_t{17}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{23})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op")),
              int64_t{1},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op")),
              int64_t{2},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op")),
              int64_t{3},
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("wlen"), int64_t{8}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op")),
              int64_t{4},
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("and"), al_sym("wlen"), int64_t{255}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_tls13_exec",
                    al_sym("suite"),
                    al_sym("h"),
                    int64_t{0},
                    al_sym("seq"),
                    al_sym("op"),
                    int64_t{5},
                    al_sym("bp"),
                    al_sym("plen"),
                    sexp(al_sym("+"), al_sym("op"), int64_t{5}),
                    sexp(al_sym("+"), al_sym("op"), sexp(al_sym("+"), int64_t{6}, al_sym("plen"))),
                    int64_t{0},
                    sexp(al_sym("+"), int64_t{256}, al_sym("ict"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sslot_zero_bytes",
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    sexp(al_sym("+"), al_sym("plen"), int64_t{22})
                  ),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_tls13_open",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("seqv"), al_sym("val")),
        sexp(al_sym("rec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("seqv"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rec")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), sexp(al_sym("or"), al_sym("ws"), al_sym("wh")), al_sym("wq")),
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
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wr"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("suite"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("seq"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wq"), int64_t{3})),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wr"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("suite"), int64_t{1}),
              sexp(al_sym(">"), al_sym("suite"), int64_t{3}),
              sexp(al_sym("<"), al_sym("seq"), int64_t{0})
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
              sexp(al_sym("<"), al_sym("rlen"), int64_t{22}),
              sexp(al_sym(">"), al_sym("rlen"), int64_t{16645})
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("clen"), al_sym("i64"), sexp(al_sym("-"), al_sym("rlen"), int64_t{21}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(al_sym("shr"), sexp(al_sym("+"), int64_t{5}, al_sym("clen")), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("clen"))),
                sexp(
                  al_sym("rp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rec")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("rpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("b0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("rpp"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("b1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("rpp"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("b2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("rpp"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("wlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("rpp"), int64_t{3})
                      ),
                      int64_t{8}
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("rpp"), int64_t{4})
                    )
                  )
                ),
                sexp(
                  al_sym("hbad"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("xor"), al_sym("b0"), int64_t{23}),
                      sexp(al_sym("xor"), al_sym("b1"), int64_t{3})
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("xor"), al_sym("b2"), int64_t{3}),
                      sexp(al_sym("xor"), al_sym("wlen"), sexp(al_sym("-"), al_sym("rlen"), int64_t{5}))
                    )
                  )
                ),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_tls13_exec",
                    al_sym("suite"),
                    al_sym("h"),
                    int64_t{1},
                    al_sym("seq"),
                    al_sym("rp"),
                    int64_t{5},
                    sexp(al_sym("+"), al_sym("rp"), int64_t{5}),
                    al_sym("clen"),
                    al_sym("op"),
                    sexp(al_sym("+"), al_sym("rp"), sexp(al_sym("+"), int64_t{5}, al_sym("clen"))),
                    int64_t{1},
                    int64_t{0}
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
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{1}),
                  sexp(al_sym("=="), al_sym("hbad"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("clen"), int64_t{1}))),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("i"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("i"))),
                            int64_t{0}
                          )
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sslot_zero_bytes",
                        sexp(al_sym("i64->ptr"), al_sym("op")),
                        al_sym("clen")
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_b_cons",
                        sexp(al_sym("fix-word"), int64_t{0}),
                        sexp(al_sym("data"), "rt_d_empty")
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ict"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("i"))),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(al_sym("j"), al_sym("i64"), al_sym("i"))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("j"), al_sym("clen")),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("j"))),
                          int64_t{0},
                          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("i"), int64_t{0}),
                        sexp(
                          al_sym("tailcall"),
                          "rt_b_cons",
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ict"), int64_t{3})),
                          sexp(al_sym("data"), "rt_d_empty")
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                            ),
                            int64_t{8},
                            al_sym("i")
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_b_cons",
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("ict"), int64_t{3})),
                            al_sym("out")
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sslot_zero_bytes",
                  sexp(al_sym("i64->ptr"), al_sym("op")),
                  al_sym("clen")
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    )
  );
}

// local
[[nodiscard]] AlVal xa_air_rt_w1d_sslot_kdf() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_hmac_into",
      sexp(
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("msg"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(
              al_sym("mlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{3})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("mlen"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
              sexp(al_sym("obuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_read",
                  sexp(al_sym("sar"), al_sym("wh"), int64_t{3}),
                  al_sym("kbuf")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("klen"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("olen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    al_sym("alg"),
                    sexp(al_sym("ptr->i64"), al_sym("kbuf")),
                    al_sym("klen"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("mlen"),
                    sexp(al_sym("ptr->i64"), al_sym("obuf"))
                  )
                ),
                sexp(
                  al_sym("nh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("olen"), int64_t{0}),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_sslot_alloc_copy",
                      sexp(al_sym("ptr->i64"), al_sym("obuf")),
                      al_sym("olen")
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("obuf"), int64_t{64}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("nh"), int64_t{3}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_hkdf_expand",
      sexp(
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("info"), al_sym("val")),
        sexp(al_sym("olenv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("info"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("olenv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{0})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(al_sym("olen"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("ilen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wi"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{3}),
              sexp(al_sym("<"), al_sym("olen"), int64_t{1}),
              sexp(al_sym(">"), al_sym("olen"), int64_t{96}),
              sexp(al_sym(">"), al_sym("ilen"), int64_t{400})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{16})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_sslot_read",
                  sexp(al_sym("sar"), al_sym("wh"), int64_t{3}),
                  al_sym("kbuf")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("klen"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("alg"), int64_t{1}),
                    int64_t{32},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("alg"), int64_t{2}),
                      int64_t{48},
                      int64_t{64}
                    )
                  )
                ),
                sexp(al_sym("tprev"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
                sexp(al_sym("mbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
                sexp(al_sym("okm"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
                sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("ctr"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("olen")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("ml"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ctr"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("memcpy"), al_sym("mbuf"), al_sym("tprev"), al_sym("hlen")),
                      sexp(al_sym("set!"), al_sym("ml"), al_sym("hlen"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ilen"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("ptr+"), al_sym("mbuf"), al_sym("ml")),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("info")), int64_t{2}),
                            int64_t{16}
                          )
                        ),
                        al_sym("ilen")
                      ),
                      sexp(al_sym("set!"), al_sym("ml"), sexp(al_sym("+"), al_sym("ml"), al_sym("ilen")))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("mbuf"),
                    al_sym("ml"),
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("ctr"))
                  ),
                  sexp(al_sym("set!"), al_sym("ml"), sexp(al_sym("+"), al_sym("ml"), int64_t{1})),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    al_sym("alg"),
                    sexp(al_sym("ptr->i64"), al_sym("kbuf")),
                    al_sym("klen"),
                    sexp(al_sym("ptr->i64"), al_sym("mbuf")),
                    al_sym("ml"),
                    sexp(al_sym("ptr->i64"), al_sym("tprev"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("take"), al_sym("i64"), sexp(al_sym("-"), al_sym("olen"), al_sym("pos")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("take"), al_sym("hlen")),
                      sexp(al_sym("set!"), al_sym("take"), al_sym("hlen"))
                    ),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("ptr+"), al_sym("okm"), al_sym("pos")),
                      al_sym("tprev"),
                      al_sym("take")
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("take")))
                  ),
                  sexp(al_sym("set!"), al_sym("ctr"), sexp(al_sym("+"), al_sym("ctr"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nh"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_sslot_alloc_copy",
                      sexp(al_sym("ptr->i64"), al_sym("okm")),
                      al_sym("olen")
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tprev"), int64_t{64}),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("mbuf"), int64_t{512}),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("okm"), int64_t{128}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nh"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("nh"), int64_t{3}))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_hkdf_iv12",
      sexp(
        sexp(al_sym("algv"), al_sym("val")),
        sexp(al_sym("hv"), al_sym("val")),
        sexp(al_sym("info"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("algv"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("info")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("alg"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa0"), int64_t{3})),
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(
              al_sym("ilen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wi"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("alg"), int64_t{1}),
              sexp(al_sym(">"), al_sym("alg"), int64_t{3}),
              sexp(al_sym(">"), al_sym("ilen"), int64_t{400})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{8})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{12})),
              sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
              sexp(al_sym("mbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{448})),
              sexp(al_sym("obuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_sslot_read", al_sym("h"), al_sym("kbuf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("klen"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ilen"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                al_sym("mbuf"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("info")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                al_sym("ilen")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("mbuf"),
              al_sym("ilen"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
            ),
            sexp(
              al_sym("call"),
              "rt_w1d_sslot_hmac_raw",
              al_sym("alg"),
              sexp(al_sym("ptr->i64"), al_sym("kbuf")),
              al_sym("klen"),
              sexp(al_sym("ptr->i64"), al_sym("mbuf")),
              sexp(al_sym("+"), al_sym("ilen"), int64_t{1}),
              sexp(al_sym("ptr->i64"), al_sym("obuf"))
            ),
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
              al_sym("obuf"),
              int64_t{12}
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("mbuf"), int64_t{448}),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("obuf"), int64_t{64}),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_aes128_ecb",
      sexp(sexp(al_sym("hv"), al_sym("val")), sexp(al_sym("blk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hv"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("blk")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{16}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{4})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{16})),
            sexp(
              al_sym("op"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("bp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("blk")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
            sexp(al_sym("kbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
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
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
              sexp(al_sym("!="), al_sym("c5"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("klen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sslot_gcm_acquire",
                    al_sym("h"),
                    int64_t{5},
                    al_sym("fl"),
                    al_sym("kbuf"),
                    al_sym("info")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("klen"), int64_t{16}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{96}),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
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
                  sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40})),
                  sexp(al_sym("mc"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{0},
                  sexp(al_sym("ptr->i64"), al_sym("kbuf"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("bp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("op")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("cep")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("cmode")),
                sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx"))),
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
                  sexp(al_sym("call-void"), "rt_w1d_sslot_gcm_release", al_sym("cep"), al_sym("cmode"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cmode"), int64_t{2}),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{16})
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("kp"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_sslot_borrow", al_sym("h"), int64_t{16}, al_sym("kbuf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("kp"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("bp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("op")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, int64_t{0}),
                sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_aes_ecb_enc_sw_run",
                  al_sym("kp"),
                  int64_t{10},
                  al_sym("bp"),
                  al_sym("op")
                ),
                sexp(al_sym("call-void"), "rt_w1d_aes_scrub_stack")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("kp"), sexp(al_sym("ptr->i64"), al_sym("kbuf"))),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("kbuf"), int64_t{16})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_secret_slot_ct_eq",
      sexp(sexp(al_sym("h1v"), al_sym("val")), sexp(al_sym("h2v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h1v"))),
          sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h2v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{0})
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
            sexp(al_sym("b1"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(al_sym("b2"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
            sexp(
              al_sym("n1"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_read",
                sexp(al_sym("sar"), al_sym("w1"), int64_t{3}),
                al_sym("b1")
              )
            ),
            sexp(
              al_sym("n2"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_sslot_read",
                sexp(al_sym("sar"), al_sym("w2"), int64_t{3}),
                al_sym("b2")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("n1"), int64_t{0}),
              sexp(al_sym("<"), al_sym("n2"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b1"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b2"), int64_t{96}),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_sslot_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("diff"), al_sym("i64"), sexp(al_sym("xor"), al_sym("n1"), al_sym("n2"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n1"), al_sym("n2")),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n1")),
                sexp(
                  al_sym("set!"),
                  al_sym("diff"),
                  sexp(
                    al_sym("or"),
                    al_sym("diff"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("b1"), al_sym("i"))
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("b2"), al_sym("i"))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b1"), int64_t{96}),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("b2"), int64_t{96}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("diff"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("true"))),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    )
  );
}

/// AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_avx512() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_p_hw",
      sexp(sexp(al_sym("stp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_pqc_hw_flags")),
          sexp(
            al_sym("rcp"),
            al_sym("i64"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_keccak_rc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_keccak1x_avx512", al_sym("stp"), al_sym("rcp")),
              int64_t{1}
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_keccak1x_hw", al_sym("stp"), al_sym("rcp"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_absorb_hw",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("n"), al_sym("rate")),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_pqc_hw_flags"), int64_t{8}),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nblk"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("n"), al_sym("rate")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_keccak1x_absorb_avx512",
              al_sym("stp"),
              al_sym("mp"),
              al_sym("nblk"),
              al_sym("rate"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_keccak_rc"))
            ),
            int64_t{1}
          ),
          sexp(al_sym("ret"), sexp(al_sym("*"), al_sym("nblk"), al_sym("rate")))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p256_comb",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("k"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
          sexp(
            al_sym("k0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{0})
          ),
          sexp(
            al_sym("k1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{8})
          ),
          sexp(
            al_sym("k2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{16})
          ),
          sexp(
            al_sym("k3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{24})
          ),
          sexp(
            al_sym("k4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{32})
          ),
          sexp(
            al_sym("w0"),
            al_sym("i64"),
            sexp(al_sym("or"), al_sym("k0"), sexp(al_sym("shl"), al_sym("k1"), int64_t{52}))
          ),
          sexp(
            al_sym("w1"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("k1"), int64_t{12}),
              sexp(al_sym("shl"), al_sym("k2"), int64_t{40})
            )
          ),
          sexp(
            al_sym("w2"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("k2"), int64_t{24}),
              sexp(al_sym("shl"), al_sym("k3"), int64_t{28})
            )
          ),
          sexp(
            al_sym("w3"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("k3"), int64_t{36}),
              sexp(al_sym("shl"), al_sym("k4"), int64_t{16})
            )
          ),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("z0"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("ny"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("z0i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("z0"))),
          sexp(al_sym("nyi"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("ny")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("u"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("w0"), int64_t{1}),
            sexp(al_sym("shl"), al_sym("w1"), int64_t{63})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("u"),
          int64_t{8},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("w1"), int64_t{1}),
            sexp(al_sym("shl"), al_sym("w2"), int64_t{63})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("u"),
          int64_t{16},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("w2"), int64_t{1}),
            sexp(al_sym("shl"), al_sym("w3"), int64_t{63})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("u"),
          int64_t{24},
          sexp(al_sym("shr"), al_sym("w3"), int64_t{1})
        ),
        sexp(al_sym("memset"), al_sym("z0"), int64_t{0}, int64_t{32}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("v0"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("u"), int64_t{0}),
                int64_t{15}
              )
            ),
            sexp(
              al_sym("neg0"),
              al_sym("i64"),
              sexp(al_sym("xor"), sexp(al_sym("shr"), al_sym("v0"), int64_t{3}), int64_t{1})
            ),
            sexp(
              al_sym("idx0"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("xor"), al_sym("v0"), sexp(al_sym("-"), int64_t{0}, al_sym("neg0"))),
                int64_t{7}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_ecc_lookup_hw",
              al_sym("sb"),
              al_sym("tp"),
              int64_t{2},
              int64_t{8},
              al_sym("idx0")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_lookup",
              al_sym("sb"),
              al_sym("tp"),
              int64_t{8},
              int64_t{8},
              al_sym("idx0")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_p256_sub_hw",
              al_sym("nyi"),
              al_sym("z0i"),
              sexp(al_sym("+"), al_sym("sb"), int64_t{32})
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_sub",
              al_sym("nyi"),
              al_sym("z0i"),
              sexp(al_sym("+"), al_sym("sb"), int64_t{32}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cmov",
            sexp(al_sym("+"), al_sym("sb"), int64_t{32}),
            al_sym("nyi"),
            int64_t{4},
            sexp(al_sym("-"), int64_t{0}, al_sym("neg0"))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{64})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{672})),
            int64_t{32}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{1})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{63}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("wj"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("u"),
                    sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("j"), int64_t{4}), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("vj"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("shr"),
                      al_sym("wj"),
                      sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("j"), int64_t{15}), int64_t{2})
                    ),
                    int64_t{15}
                  )
                ),
                sexp(
                  al_sym("neg"),
                  al_sym("i64"),
                  sexp(al_sym("xor"), sexp(al_sym("shr"), al_sym("vj"), int64_t{3}), int64_t{1})
                ),
                sexp(
                  al_sym("idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("xor"), al_sym("vj"), sexp(al_sym("-"), int64_t{0}, al_sym("neg"))),
                    int64_t{7}
                  )
                ),
                sexp(
                  al_sym("tj"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("tp"), sexp(al_sym("shl"), al_sym("j"), int64_t{9}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_ecc_lookup_hw",
                    sexp(al_sym("+"), al_sym("sb"), int64_t{96}),
                    al_sym("tj"),
                    int64_t{2},
                    int64_t{8},
                    al_sym("idx")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_p256_madd_hw",
                    al_sym("sb"),
                    sexp(al_sym("+"), al_sym("sb"), int64_t{96}),
                    al_sym("neg"),
                    sexp(al_sym("+"), al_sym("sb"), int64_t{320})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_ecc_lookup",
                    sexp(al_sym("+"), al_sym("sb"), int64_t{96}),
                    al_sym("tj"),
                    int64_t{8},
                    int64_t{8},
                    al_sym("idx")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_ecc_p256_madd_sw",
                    al_sym("sb"),
                    sexp(al_sym("+"), al_sym("sb"), int64_t{96}),
                    al_sym("neg"),
                    sexp(al_sym("+"), al_sym("sb"), int64_t{320})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("idx63"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), int64_t{24}),
                  int64_t{60}
                ),
                int64_t{7}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_ecc_lookup_hw",
              sexp(al_sym("+"), al_sym("sb"), int64_t{192}),
              sexp(al_sym("+"), al_sym("tp"), int64_t{32256}),
              int64_t{2},
              int64_t{8},
              al_sym("idx63")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_lookup",
              sexp(al_sym("+"), al_sym("sb"), int64_t{192}),
              sexp(al_sym("+"), al_sym("tp"), int64_t{32256}),
              int64_t{8},
              int64_t{8},
              al_sym("idx63")
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{256})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{672})),
            int64_t{32}
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("u"), int64_t{32}),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ny"), int64_t{32})
      )
    )
  );
}

/// Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths).
[[nodiscard]] AlVal xa_air_rt_w1d_simd_x64_stubs() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_aead_chacha20_avx512",
      sexp(sexp(al_sym("ctx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_sha512_blocks_avx512",
      sexp(
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_aead_aes256_gcm_siv_hw",
      sexp(sexp(al_sym("ctx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_keccak1x_avx512",
      sexp(sexp(al_sym("stp"), al_sym("i64")), sexp(al_sym("rcp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_keccak1x_absorb_avx512",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("nblk"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64")),
        sexp(al_sym("rcp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_argon2_fill_block_avx512",
      sexp(
        sexp(al_sym("dstp"), al_sym("i64")),
        sexp(al_sym("prevp"), al_sym("i64")),
        sexp(al_sym("refp"), al_sym("i64")),
        sexp(al_sym("xorp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_argon2_fill_block_avx2",
      sexp(
        sexp(al_sym("dstp"), al_sym("i64")),
        sexp(al_sym("prevp"), al_sym("i64")),
        sexp(al_sym("refp"), al_sym("i64")),
        sexp(al_sym("xorp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_resolve",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          )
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
            sexp(al_sym("!="), al_sym("sub"), int64_t{64}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_type"),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bk"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("bo"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
              ),
              sexp(
                al_sym("blen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("bk"), int64_t{7}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("bk"), int64_t{2}), int64_t{16}),
                  al_sym("bo")
                ),
                al_sym("blen")
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("oid"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                    ),
                    sexp(
                      al_sym("tc_oid"),
                      al_sym("i64"),
                      sexp(al_sym("tc-load"), al_sym("ext-bytes-owner-id"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("oid"), al_sym("tc_oid")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_wrong_thr")),
                      sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sg"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{32})
                      ),
                      sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("sg"), int64_t{4095})),
                      sexp(al_sym("egen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sg"), int64_t{12})),
                      sexp(
                        al_sym("tptr"),
                        al_sym("i64"),
                        sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-ptr"))
                      ),
                      sexp(
                        al_sym("tcap"),
                        al_sym("i64"),
                        sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-cap"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                      )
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
                            sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("egen"), int64_t{8}), int64_t{1})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("bo"), al_sym("blen"))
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
      "rt_ext_bytes_p",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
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
              int64_t{64}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_from_str",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("slen"), int64_t{1073741824}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_len_max")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{48})),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{12352}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{7}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("slen")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{40}, int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(al_sym("+"), al_sym("p"), int64_t{8}),
              sexp(al_sym("val->i64"), al_sym("s"))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_len",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("blen"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_u8_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{1}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{1}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_u16_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{2}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{2}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_u32_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{4}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{4}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_i64_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{8}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{8}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("raw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_i64_to_val", al_sym("raw"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_u64_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{8}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{8}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("raw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("raw"), int64_t{1152921504606846976LL}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("raw"), int64_t{3}))
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_u64_to_val", al_sym("raw"))
            )
          )
        )
      )
    )
  );
}

/// R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_slice",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("n_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("n")))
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
                sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{48})),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                sexp(
                  al_sym("vp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("bk"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8})
                ),
                sexp(
                  al_sym("bo"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{16})
                ),
                sexp(
                  al_sym("sg"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{32})
                ),
                sexp(
                  al_sym("oid"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{40})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{12352}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{7}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{16},
                sexp(al_sym("+"), al_sym("bo"), al_sym("off"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("n")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("sg")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{40}, al_sym("oid")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("bk"), int64_t{7}),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(al_sym("+"), al_sym("p"), int64_t{8}),
                  al_sym("bk")
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_to_str",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("n_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("n")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{12}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
                sexp(
                  al_sym("vp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("bk"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8})
                ),
                sexp(
                  al_sym("bo"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{16})
                ),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("bk"), int64_t{7}),
                    sexp(al_sym("+"), al_sym("bo"), al_sym("off")),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), sexp(al_sym("-"), al_sym("bk"), int64_t{2}), int64_t{16}),
                      sexp(al_sym("+"), al_sym("bo"), al_sym("off"))
                    )
                  )
                )
              ),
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
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("n")
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_crc32c",
      sexp(
        sexp(al_sym("seed_v"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("n_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("seed_v"))),
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("n")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{12}), int64_t{1})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_crc32c_raw",
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("sar"), al_sym("sw"), int64_t{3}),
                      int64_t{4294967295LL}
                    ),
                    sexp(al_sym("+"), al_sym("base"), al_sym("off")),
                    al_sym("n")
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("i64->val"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("c"), int64_t{4294967295LL}), int64_t{3})
                )
              )
            )
          )
        )
      )
    )
  );
}

/// R2 ext-bytes comparison and !ffi wrap leaves.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_ops_b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("aw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("aw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{64}
            ),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("bw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("ba"), al_sym("i64")), sexp(al_sym("la"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("a")),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("bb"), al_sym("i64")), sexp(al_sym("lb"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("b")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("la"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("la"), int64_t{12}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  al_sym("ba"),
                  al_sym("la"),
                  al_sym("bb"),
                  al_sym("lb")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_eq_str_at",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("off"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("blen"), al_sym("off")))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("slen"), int64_t{12}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  sexp(al_sym("+"), al_sym("base"), al_sym("off")),
                  al_sym("slen"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("sw"), int64_t{2}), int64_t{16}),
                  al_sym("slen")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_cmp_str_range",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("n_v"), al_sym("val")),
        sexp(al_sym("key"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("nw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("n")))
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
                  al_sym("klen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("kw"), int64_t{2})),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("mlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("n"), al_sym("klen")),
                    al_sym("n"),
                    al_sym("klen")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{12}), int64_t{1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p1"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off")))
                  ),
                  sexp(
                    al_sym("p2"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("mlen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("b1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), al_sym("p1"), al_sym("i"), int64_t{1}, int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("b2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i8"), al_sym("p2"), al_sym("i"), int64_t{1}, int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("b1"), al_sym("b2")),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("b1"), al_sym("b2")),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{8}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("n"), al_sym("klen")),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("n"), al_sym("klen")),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{8}))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_ext_bytes_wrap",
      sexp(sexp(al_sym("tok_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_bad_thr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("tw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("tok_v")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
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
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70072})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_bad_thr")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3})),
                sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{4095})),
                sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{12})),
                sexp(
                  al_sym("oid"),
                  al_sym("i64"),
                  sexp(al_sym("tc-load"), al_sym("ext-bytes-owner-id"))
                ),
                sexp(
                  al_sym("tptr"),
                  al_sym("i64"),
                  sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-ptr"))
                ),
                sexp(
                  al_sym("tcap"),
                  al_sym("i64"),
                  sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-cap"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("gen"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("gen"), int64_t{281474976710656LL}),
                  sexp(al_sym("=="), al_sym("oid"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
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
                      sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{1})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("bptr"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                    ),
                    sexp(
                      al_sym("mlen"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    ),
                    sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{48})),
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{12352}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{7}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("bptr")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("mlen")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("tok")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{40}, al_sym("oid")),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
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

/// R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_prescan() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_vis_add",
      sexp(
        sexp(al_sym("obj"), al_sym("i64")),
        sexp(al_sym("vp_slot"), al_sym("i64")),
        sexp(al_sym("vc_slot"), al_sym("i64")),
        sexp(al_sym("vn_slot"), al_sym("i64")),
        sexp(al_sym("vm_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vp_slot")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vc_slot")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("vcnt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vn_slot")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("vcap"), int64_t{1})),
              sexp(
                al_sym("j"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("shr"), al_sym("obj"), int64_t{3}),
                      int64_t{-7046029254386353131LL}
                    ),
                    int64_t{32}
                  ),
                  al_sym("mask")
                )
              ),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vptr")),
                  al_sym("j"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("k"), int64_t{0}),
                sexp(al_sym("!="), al_sym("k"), al_sym("obj"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("j"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), al_sym("mask"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("k"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vptr")),
                  al_sym("j"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("k"), al_sym("obj")),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u>="),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("vcnt"), int64_t{1}), int64_t{1}),
                al_sym("vcap")
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("vcap"), int64_t{1})),
                  sexp(
                    al_sym("nbuf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_mmap_anon",
                      sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("vcap")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ok"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("vptr")),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("nj"),
                              al_sym("i64"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("shr"),
                                  sexp(
                                    al_sym("*"),
                                    sexp(al_sym("shr"), al_sym("ok"), int64_t{3}),
                                    int64_t{-7046029254386353131LL}
                                  ),
                                  int64_t{32}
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
                                sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                                al_sym("nj"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("nj"),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nj"), int64_t{1}), al_sym("nmask"))
                            )
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                            al_sym("nj"),
                            int64_t{8},
                            int64_t{0},
                            al_sym("ok")
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("vm_slot")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("_u"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_pal_munmap",
                          al_sym("vptr"),
                          sexp(al_sym("shl"), al_sym("vcap"), int64_t{3})
                        )
                      )
                    ),
                    sexp(al_sym("progn"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vp_slot")),
                  int64_t{0},
                  al_sym("nbuf")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vc_slot")),
                  int64_t{0},
                  al_sym("ncap")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("vm_slot")),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(al_sym("set!"), al_sym("vptr"), al_sym("nbuf")),
                sexp(al_sym("set!"), al_sym("mask"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                sexp(
                  al_sym("set!"),
                  al_sym("j"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("*"),
                        sexp(al_sym("shr"), al_sym("obj"), int64_t{3}),
                        int64_t{-7046029254386353131LL}
                      ),
                      int64_t{32}
                    ),
                    al_sym("mask")
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("vptr")),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("j"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), al_sym("mask"))
                  )
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("vptr")),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              al_sym("obj")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("vn_slot")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("vcnt"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_prescan_no_host_chk",
      sexp(sexp(al_sym("root_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                  int64_t{0}
                ),
                int64_t{2}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rtg"), al_sym("i64"), sexp(al_sym("and"), al_sym("root_i"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{0}),
                sexp(al_sym("=="), al_sym("root_i"), int64_t{7}),
                sexp(al_sym("=="), al_sym("rtg"), int64_t{3})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("wl_stk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
              sexp(al_sym("vis_stk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1024})),
              sexp(al_sym("vp_slot"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
              sexp(al_sym("vc_slot"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
              sexp(al_sym("vn_slot"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
              sexp(al_sym("vm_slot"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
              sexp(al_sym("wl_ptr"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("wl_stk"))),
              sexp(al_sym("wl_cap"), al_sym("i64"), int64_t{64}),
              sexp(al_sym("wl_len"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("wl_mmap"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("found"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("memset"),
              al_sym("vis_stk"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{1024}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("vp_slot"),
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("vis_stk"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vc_slot"), int64_t{0}, int64_t{128}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vn_slot"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vm_slot"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("wl_stk"), int64_t{0}, al_sym("root_i")),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("found"), int64_t{0}),
                sexp(al_sym(">"), al_sym("wl_len"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("wl_len"), sexp(al_sym("-"), al_sym("wl_len"), int64_t{1})),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wl_ptr")),
                      al_sym("wl_len"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("w"), int64_t{7}),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{3})
                  ),
                  sexp(al_sym("continue"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), al_sym("tg"))),
                    sexp(
                      al_sym("seen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_eb_vis_add",
                        al_sym("obj"),
                        sexp(al_sym("ptr->i64"), al_sym("vp_slot")),
                        sexp(al_sym("ptr->i64"), al_sym("vc_slot")),
                        sexp(al_sym("ptr->i64"), al_sym("vn_slot")),
                        sexp(al_sym("ptr->i64"), al_sym("vm_slot"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("seen"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("seen"), int64_t{0}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                      ),
                      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                      sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                      sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("se"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8}),
                            int64_t{7}
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                        sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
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
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("obj"), int64_t{16}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                            sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{32})),
                              sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("se"),
                                  sexp(
                                    al_sym("+"),
                                    sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                                    sexp(
                                      al_sym("shl"),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8}),
                                      int64_t{3}
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                                  sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("obj"), al_sym("totb")))
                                )
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("cw"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
                          ),
                          sexp(al_sym("ctg"), al_sym("i64"), sexp(al_sym("and"), al_sym("cw"), int64_t{7}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("ctg"), int64_t{0}),
                            sexp(al_sym("!="), al_sym("cw"), int64_t{7}),
                            sexp(al_sym("!="), al_sym("ctg"), int64_t{3})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">="), al_sym("wl_len"), al_sym("wl_cap")),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{1})),
                                  sexp(
                                    al_sym("nbuf"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("call"),
                                      "rt_pal_mmap_anon",
                                      sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("or"),
                                    sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                                    sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                                    sexp(al_sym("break"))
                                  )
                                ),
                                sexp(
                                  al_sym("memcpy"),
                                  sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                                  sexp(al_sym("i64->ptr"), al_sym("wl_ptr")),
                                  sexp(al_sym("shl"), al_sym("wl_len"), int64_t{3})
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("wl_mmap"), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("_u1"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("call"),
                                          "rt_pal_munmap",
                                          al_sym("wl_ptr"),
                                          sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{3})
                                        )
                                      )
                                    ),
                                    sexp(al_sym("progn"))
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("wl_ptr"), al_sym("nbuf")),
                                sexp(al_sym("set!"), al_sym("wl_cap"), al_sym("ncap")),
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
                              al_sym("cw")
                            ),
                            sexp(al_sym("set!"), al_sym("wl_len"), sexp(al_sym("+"), al_sym("wl_len"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("wl_mmap"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_u2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_munmap",
                      al_sym("wl_ptr"),
                      sexp(al_sym("shl"), al_sym("wl_cap"), int64_t{3})
                    )
                  )
                ),
                sexp(al_sym("progn"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vm_slot"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_u3"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_munmap",
                      sexp(al_sym("load"), al_sym("i64"), al_sym("vp_slot"), int64_t{0}),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("vc_slot"), int64_t{0}),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(al_sym("progn"))
              )
            ),
            sexp(al_sym("ret"), al_sym("found"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_prescan_no_host",
      sexp(sexp(al_sym("root_i"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                  int64_t{0}
                ),
                int64_t{2}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_ext_bytes_prescan_no_host_chk", al_sym("root_i")),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_escape"))
          ),
          sexp(al_sym("ret"))
        )
      )
    )
  );
}

/// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_dot_win() {
  return sexp(
    al_sym("windows"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
        sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
        sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym(">="), al_sym("dim"), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("y0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("y1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
            sexp(
              al_sym("set!"),
              al_sym("y0"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pa"),
                  int64_t{0}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pb"),
                  int64_t{0}
                ),
                al_sym("y0")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("y1"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pa"),
                  int64_t{32}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pb"),
                  int64_t{32}
                ),
                al_sym("y1")
              )
            ),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pb"),
                    int64_t{0}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sv"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))
              ),
              sexp(
                al_sym("wv"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sv"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sv"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("hv"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("wv"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("wv"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
        sexp(
          al_sym("set!"),
          al_sym("acc"),
          sexp(
            al_sym("fadd"),
            al_sym("acc"),
            sexp(
              al_sym("fmul"),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
        sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("acc"))
    )
  );
}

/// Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_dot_simd() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w1x_f32_dot_ext_simd",
      sexp(
        sexp(al_sym("pa_i"), al_sym("i64")),
        sexp(al_sym("pb_i"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("impl"),
        xa_air_rt_w1d_ext_bytes_f32_dot_win(),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym(">="), al_sym("dim"), int64_t{8})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("y0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y2"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y3"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("lim64"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-64}))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("lim64")),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{0}
                        ),
                        al_sym("y0")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{32}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{32}
                        ),
                        al_sym("y1")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y2"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{64}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{64}
                        ),
                        al_sym("y2")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y3"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{96}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{96}
                        ),
                        al_sym("y3")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{128}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{128}
                        ),
                        al_sym("y0")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{160}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{160}
                        ),
                        al_sym("y1")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y2"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{192}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{192}
                        ),
                        al_sym("y2")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y3"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{224}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{224}
                        ),
                        al_sym("y3")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{256})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{64}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{32}), al_sym("dim")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{0}
                        ),
                        al_sym("y0")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{32}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{32}
                        ),
                        al_sym("y1")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y2"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{64}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{64}
                        ),
                        al_sym("y2")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y3"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{96}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{96}
                        ),
                        al_sym("y3")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{128})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{128})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{16}), al_sym("dim")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{0}
                        ),
                        al_sym("y0")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{32}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{32}
                        ),
                        al_sym("y1")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pb"),
                          int64_t{0}
                        ),
                        al_sym("y0")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("sv"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      sexp(
                        al_sym("vadd"),
                        sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2")),
                        sexp(al_sym("vadd"), al_sym("y1"), al_sym("y3"))
                      )
                    ),
                    sexp(
                      al_sym("wv"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vadd"),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{1}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("hv"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vadd"),
                        sexp(
                          al_sym("vget"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("wv"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vget"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("wv"),
                          int64_t{1}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("vzeroupper")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n2"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n3"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("set!"),
                al_sym("n0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pb"),
                    int64_t{0}
                  ),
                  al_sym("n0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("n1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pb"),
                    int64_t{16}
                  ),
                  al_sym("n1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("n2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pb"),
                    int64_t{32}
                  ),
                  al_sym("n2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("n3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pa"),
                    int64_t{48}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    al_sym("pb"),
                    int64_t{48}
                  ),
                  al_sym("n3")
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pa"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pb"),
                      int64_t{0}
                    ),
                    al_sym("n0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pa"),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pb"),
                      int64_t{16}
                    ),
                    al_sym("n1")
                  )
                ),
                sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("dim")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pa"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("pb"),
                      int64_t{0}
                    ),
                    al_sym("n0")
                  )
                ),
                sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))
                ),
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  sexp(al_sym("vadd"), al_sym("n1"), al_sym("n3"))
                ),
                sexp(
                  al_sym("w01"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vadd"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("lo"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("hi"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("w23"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vadd"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("lo"),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("hi"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("h"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("w01"), al_sym("w23"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  al_sym("acc"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                    sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        )
      )
    )
  );
}

/// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_l2_win() {
  return sexp(
    al_sym("windows"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
        sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
        sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym(">="), al_sym("dim"), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("y0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("y1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("neg1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(
                al_sym("vbcast"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("f64->f32"), sexp(al_sym("f"), -1.0))
              )
            ),
            sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d0"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  sexp(
                    al_sym("vfma"),
                    al_sym("neg1"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      al_sym("pb"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      al_sym("pa"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("y0"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d1"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  sexp(
                    al_sym("vfma"),
                    al_sym("neg1"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      al_sym("pb"),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      al_sym("pa"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(al_sym("vfma"), al_sym("d1"), al_sym("d1"), al_sym("y1"))
              )
            ),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pb"),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pa"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("y0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sv"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))
              ),
              sexp(
                al_sym("wv"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sv"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vwiden"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vget"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                      al_sym("sv"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("hv"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(
                  al_sym("vadd"),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("wv"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("wv"),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(al_sym("vzeroupper")),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("df"),
              al_sym("f64"),
              sexp(
                al_sym("fsub"),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("acc"),
            sexp(al_sym("fadd"), al_sym("acc"), sexp(al_sym("fmul"), al_sym("df"), al_sym("df")))
          )
        ),
        sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
        sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("acc"))
    )
  );
}

/// Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_l2_simd() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w1x_f32_l2_ext_simd",
      sexp(
        sexp(al_sym("pa_i"), al_sym("i64")),
        sexp(al_sym("pb_i"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("impl"),
        xa_air_rt_w1d_ext_bytes_f32_l2_win(),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym(">="), al_sym("dim"), int64_t{8})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("y0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y2"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("y3"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("neg1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(
                      al_sym("vbcast"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      sexp(al_sym("f64->f32"), sexp(al_sym("f"), -1.0))
                    )
                  ),
                  sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-32}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d0"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("d1"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{32}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{32}
                          )
                        )
                      ),
                      sexp(
                        al_sym("d2"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{64}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{64}
                          )
                        )
                      ),
                      sexp(
                        al_sym("d3"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{96}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{96}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("y0"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(al_sym("vfma"), al_sym("d1"), al_sym("d1"), al_sym("y1"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y2"),
                      sexp(al_sym("vfma"), al_sym("d2"), al_sym("d2"), al_sym("y2"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y3"),
                      sexp(al_sym("vfma"), al_sym("d3"), al_sym("d3"), al_sym("y3"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{128})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{16}), al_sym("dim")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d0"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("d1"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{32}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{32}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("y0"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y1"),
                      sexp(al_sym("vfma"), al_sym("d1"), al_sym("d1"), al_sym("y1"))
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("d0"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        sexp(
                          al_sym("vfma"),
                          al_sym("neg1"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pb"),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            al_sym("pa"),
                            int64_t{0}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("y0"),
                      sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("y0"))
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("sv"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      sexp(
                        al_sym("vadd"),
                        sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2")),
                        sexp(al_sym("vadd"), al_sym("y1"), al_sym("y3"))
                      )
                    ),
                    sexp(
                      al_sym("wv"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vadd"),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{1}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("hv"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vadd"),
                        sexp(
                          al_sym("vget"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("wv"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vget"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("wv"),
                          int64_t{1}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("vzeroupper")),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                      sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("df"),
                    al_sym("f64"),
                    sexp(
                      al_sym("fsub"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("fadd"), al_sym("acc"), sexp(al_sym("fmul"), al_sym("df"), al_sym("df")))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n2"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("n3"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{4}))
              ),
              sexp(
                al_sym("neg1"),
                sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  sexp(al_sym("f64->f32"), sexp(al_sym("f"), -1.0))
                )
              ),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("d1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{16}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("d2"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{32}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("d3"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{48}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{48}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("n0"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vfma"), al_sym("d1"), al_sym("d1"), al_sym("n1"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n2"),
                  sexp(al_sym("vfma"), al_sym("d2"), al_sym("d2"), al_sym("n2"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n3"),
                  sexp(al_sym("vfma"), al_sym("d3"), al_sym("d3"), al_sym("n3"))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("d1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{16}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("n0"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vfma"), al_sym("d1"), al_sym("d1"), al_sym("n1"))
                ),
                sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("dim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                    sexp(
                      al_sym("vfma"),
                      al_sym("neg1"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pb"),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                        al_sym("pa"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("d0"), al_sym("d0"), al_sym("n0"))
                ),
                sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))
                ),
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                  sexp(al_sym("vadd"), al_sym("n1"), al_sym("n3"))
                ),
                sexp(
                  al_sym("w01"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vadd"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("lo"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("hi"),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("w23"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vadd"),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("lo"),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("vwiden"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                        al_sym("hi"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("h"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("w01"), al_sym("w23"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("h"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("df"),
                    al_sym("f64"),
                    sexp(
                      al_sym("fsub"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("fadd"), al_sym("acc"), sexp(al_sym("fmul"), al_sym("df"), al_sym("df")))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa_i"))),
              sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb_i"))),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("df"),
                    al_sym("f64"),
                    sexp(
                      al_sym("fsub"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("fadd"), al_sym("acc"), sexp(al_sym("fmul"), al_sym("df"), al_sym("df")))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        )
      )
    )
  );
}

/// Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_api() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_f32_dot_at_u",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("qw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("qw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("qw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5}))
            ),
            sexp(
              al_sym("bk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(
              al_sym("bo"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
            ),
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("bk"), int64_t{2}), int64_t{16}),
                al_sym("bo")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("bk"), int64_t{7}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                  sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("oid"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                    ),
                    sexp(
                      al_sym("sg"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{32})
                    ),
                    sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("sg"), int64_t{4095})),
                    sexp(al_sym("egen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sg"), int64_t{12})),
                    sexp(
                      al_sym("tptr"),
                      al_sym("i64"),
                      sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-ptr"))
                    ),
                    sexp(
                      al_sym("tcap"),
                      al_sym("i64"),
                      sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-cap"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("oid"), sexp(al_sym("tc-load"), al_sym("ext-bytes-owner-id"))),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_wrong_thr")),
                      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap")),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("egen"), int64_t{8}), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("base"), al_sym("bo"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("dw"), int64_t{3})),
              sexp(
                al_sym("qlen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("qw"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dim"), al_sym("qlen")),
                sexp(al_sym(">"), al_sym("dim"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("nbytes"), al_sym("blen")),
                  sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("nbytes")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{8}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dim"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f32_dot_ext_simd",
              sexp(al_sym("+"), al_sym("base"), al_sym("off")),
              sexp(al_sym("+"), al_sym("qw"), int64_t{11}),
              al_sym("dim")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_f32_l2_at_u",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("qw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("qw"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("qw"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5}))
            ),
            sexp(
              al_sym("bk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
            ),
            sexp(
              al_sym("bo"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
            ),
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
            ),
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("bk"), int64_t{2}), int64_t{16}),
                al_sym("bo")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("bk"), int64_t{7}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("wasm32"),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                  sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("oid"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                    ),
                    sexp(
                      al_sym("sg"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{32})
                    ),
                    sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("sg"), int64_t{4095})),
                    sexp(al_sym("egen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sg"), int64_t{12})),
                    sexp(
                      al_sym("tptr"),
                      al_sym("i64"),
                      sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-ptr"))
                    ),
                    sexp(
                      al_sym("tcap"),
                      al_sym("i64"),
                      sexp(al_sym("tc-load"), al_sym("ext-bytes-tab-cap"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("oid"), sexp(al_sym("tc-load"), al_sym("ext-bytes-owner-id"))),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_wrong_thr")),
                      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap")),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("egen"), int64_t{8}), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_eb_revoked")),
                      sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("base"), al_sym("bo"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("dw"), int64_t{3})),
              sexp(
                al_sym("qlen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("qw"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dim"), al_sym("qlen")),
                sexp(al_sym(">"), al_sym("dim"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("nbytes"), al_sym("blen")),
                  sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), al_sym("nbytes")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{8}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dim"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_f32_l2_ext_simd",
              sexp(al_sym("+"), al_sym("base"), al_sym("off")),
              sexp(al_sym("+"), al_sym("qw"), int64_t{11}),
              al_sym("dim")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_f32_dot_at",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("f64"),
            sexp(
              al_sym("call"),
              "rt_ext_bytes_f32_dot_at_u",
              al_sym("v"),
              al_sym("off_v"),
              al_sym("q"),
              al_sym("dim_v")
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_f64_box", al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ext_bytes_f32_l2_at",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("f64"),
            sexp(
              al_sym("call"),
              "rt_ext_bytes_f32_l2_at_u",
              al_sym("v"),
              al_sym("off_v"),
              al_sym("q"),
              al_sym("dim_v")
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_f64_box", al_sym("s"))
      )
    )
  );
}

/// Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_batch_api() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_f32_dots_chk",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("eb"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bo_v"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rs_v"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ids"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v"))),
          sexp(al_sym("wt"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("out")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wq"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wq")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wi")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wt"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wt")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("wt")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                al_sym("wb"),
                sexp(
                  al_sym("or"),
                  al_sym("wd"),
                  sexp(al_sym("or"), al_sym("wr"), sexp(al_sym("or"), al_sym("wo"), al_sym("wc")))
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("_base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("bo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
              sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
              sexp(al_sym("rs"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
              sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wc"), int64_t{3})),
              sexp(
                al_sym("qlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{3})
              ),
              sexp(
                al_sym("ilen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wi")), int64_t{3})
              ),
              sexp(
                al_sym("olen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wt")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("bo"), int64_t{0}),
                sexp(al_sym(">"), al_sym("bo"), al_sym("blen")),
                sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dim"), al_sym("qlen")),
                sexp(al_sym(">"), al_sym("dim"), int64_t{268435456}),
                sexp(al_sym("<"), al_sym("rs"), int64_t{0}),
                sexp(al_sym(">"), al_sym("rs"), int64_t{268435456}),
                sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                sexp(al_sym(">"), al_sym("cnt"), al_sym("olen")),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym(">"), al_sym("off"), al_sym("ilen")),
                sexp(al_sym(">"), al_sym("cnt"), sexp(al_sym("-"), al_sym("ilen"), al_sym("off")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("avail"), al_sym("i64"), sexp(al_sym("-"), al_sym("blen"), al_sym("bo"))),
                  sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("dbytes"), al_sym("avail")),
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
                      al_sym("max_off"),
                      al_sym("i64"),
                      sexp(al_sym("-"), al_sym("avail"), al_sym("dbytes"))
                    ),
                    sexp(al_sym("sbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
                    sexp(
                      al_sym("max_id"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sbytes"), int64_t{0}),
                        int64_t{2147483647},
                        sexp(al_sym("udiv"), al_sym("max_off"), al_sym("sbytes"))
                      )
                    ),
                    sexp(
                      al_sym("ip"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wi"), int64_t{11}))
                    ),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("id"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              al_sym("ip"),
                              sexp(al_sym("+"), al_sym("off"), al_sym("i")),
                              int64_t{4},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("id"), int64_t{0}),
                          sexp(al_sym(">"), al_sym("id"), al_sym("max_id"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_prim_oob"),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("*"),
                    al_sym("cnt"),
                    sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{4}), int64_t{1})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_ext_bytes_f32_dot_batch",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_f32_dots_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("bo_v"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v"),
            al_sym("out")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_f32_dots",
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bo_v")), int64_t{3})
            ),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ids")), int64_t{11}),
              sexp(
                al_sym("shl"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
                int64_t{2}
              )
            ),
            int64_t{0},
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
            sexp(al_sym("+"), al_sym("p"), int64_t{16})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_ext_bytes_f32_dot_batch",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
          int64_t{0}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_b_ext_bytes_f32_dot_batch",
          al_sym("q"),
          al_sym("eb"),
          al_sym("bo_v"),
          al_sym("dim_v"),
          al_sym("rs_v"),
          al_sym("ids"),
          al_sym("off_v"),
          al_sym("cnt_v"),
          al_sym("out")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_f32_dots_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("bo_v"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v"),
            al_sym("out")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_f32_dots",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
          sexp(
            al_sym("+"),
            al_sym("base"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bo_v")), int64_t{3})
          ),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ids")), int64_t{11}),
            sexp(
              al_sym("shl"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
              int64_t{2}
            )
          ),
          int64_t{0},
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
        )
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  );
}

/// Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
/// to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
/// transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_seq_x64() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dots_seq_x64",
      sexp(
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64")),
        sexp(al_sym("rb4"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("windows"), sexp(al_sym("ret"))),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-8})),
              sexp(
                al_sym("rem"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("dim"), sexp(al_sym("and"), al_sym("dim"), int64_t{-8}))
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("rowp"), al_sym("i64"), al_sym("fp"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{4}), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("pa0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rowp"))),
                  sexp(
                    al_sym("pa1"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("rowp"), al_sym("rb4")))
                  ),
                  sexp(
                    al_sym("pa2"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("rowp"), sexp(al_sym("shl"), al_sym("rb4"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("pa3"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("rowp"), sexp(al_sym("*"), int64_t{3}, al_sym("rb4")))
                    )
                  ),
                  sexp(
                    al_sym("l0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("h0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("l1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("h1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("l2"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("h2"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("l3"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("h3"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("r"), int64_t{4}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pa"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("rowp"), sexp(al_sym("*"), al_sym("r"), al_sym("rb4")))
                          )
                        ),
                        sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
                        sexp(
                          al_sym("a0"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                        ),
                        sexp(
                          al_sym("a1"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                        ),
                        sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
                        sexp(
                          al_sym("set!"),
                          al_sym("a0"),
                          sexp(
                            al_sym("vfma"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pa"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pq"),
                              int64_t{0}
                            ),
                            al_sym("a0")
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("a1"),
                          sexp(
                            al_sym("vfma"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pa"),
                              int64_t{32}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pq"),
                              int64_t{32}
                            ),
                            al_sym("a1")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
                        sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
                        sexp(
                          al_sym("set!"),
                          al_sym("a0"),
                          sexp(
                            al_sym("vfma"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pa"),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                              al_sym("pq"),
                              int64_t{0}
                            ),
                            al_sym("a0")
                          )
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("sv"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                            sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))
                          ),
                          sexp(
                            al_sym("wv"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                            sexp(
                              al_sym("vadd"),
                              sexp(
                                al_sym("vwiden"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                                sexp(
                                  al_sym("vget"),
                                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                                  al_sym("sv"),
                                  int64_t{0}
                                )
                              ),
                              sexp(
                                al_sym("vwiden"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                                sexp(
                                  al_sym("vget"),
                                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                                  al_sym("sv"),
                                  int64_t{1}
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("set!"),
                              al_sym("l0"),
                              sexp(
                                al_sym("vget"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                al_sym("wv"),
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("h0"),
                              sexp(
                                al_sym("vget"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                al_sym("wv"),
                                int64_t{1}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("r"), int64_t{1}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("set!"),
                                al_sym("l1"),
                                sexp(
                                  al_sym("vget"),
                                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                  al_sym("wv"),
                                  int64_t{0}
                                )
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("h1"),
                                sexp(
                                  al_sym("vget"),
                                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                  al_sym("wv"),
                                  int64_t{1}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("r"), int64_t{2}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("l2"),
                                  sexp(
                                    al_sym("vget"),
                                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                    al_sym("wv"),
                                    int64_t{0}
                                  )
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("h2"),
                                  sexp(
                                    al_sym("vget"),
                                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                    al_sym("wv"),
                                    int64_t{1}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("l3"),
                                  sexp(
                                    al_sym("vget"),
                                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                    al_sym("wv"),
                                    int64_t{0}
                                  )
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("h3"),
                                  sexp(
                                    al_sym("vget"),
                                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                                    al_sym("wv"),
                                    int64_t{1}
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
                  )
                ),
                sexp(al_sym("vzeroupper")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("s0"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(al_sym("vadd"), al_sym("l0"), al_sym("h0"))
                    ),
                    sexp(
                      al_sym("d0"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s0"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s0"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("s1"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(al_sym("vadd"), al_sym("l1"), al_sym("h1"))
                    ),
                    sexp(
                      al_sym("d1"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s1"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s1"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("s2"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(al_sym("vadd"), al_sym("l2"), al_sym("h2"))
                    ),
                    sexp(
                      al_sym("d2"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s2"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s2"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("s3"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(al_sym("vadd"), al_sym("l3"), al_sym("h3"))
                    ),
                    sexp(
                      al_sym("d3"),
                      al_sym("f64"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s3"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("s3"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rem"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("k"), al_sym("i64"), al_sym("lim8")),
                        sexp(
                          al_sym("pq"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("qp"), sexp(al_sym("shl"), al_sym("lim8"), int64_t{2}))
                          )
                        ),
                        sexp(
                          al_sym("t0"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("pa0"), sexp(al_sym("shl"), al_sym("lim8"), int64_t{2}))
                        ),
                        sexp(
                          al_sym("t1"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("pa1"), sexp(al_sym("shl"), al_sym("lim8"), int64_t{2}))
                        ),
                        sexp(
                          al_sym("t2"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("pa2"), sexp(al_sym("shl"), al_sym("lim8"), int64_t{2}))
                        ),
                        sexp(
                          al_sym("t3"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("pa3"), sexp(al_sym("shl"), al_sym("lim8"), int64_t{2}))
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("qv"),
                              al_sym("f64"),
                              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0}))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d0"),
                            sexp(
                              al_sym("fadd"),
                              al_sym("d0"),
                              sexp(
                                al_sym("fmul"),
                                al_sym("qv"),
                                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("t0"), int64_t{0}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d1"),
                            sexp(
                              al_sym("fadd"),
                              al_sym("d1"),
                              sexp(
                                al_sym("fmul"),
                                al_sym("qv"),
                                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("t1"), int64_t{0}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d2"),
                            sexp(
                              al_sym("fadd"),
                              al_sym("d2"),
                              sexp(
                                al_sym("fmul"),
                                al_sym("qv"),
                                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("t2"), int64_t{0}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("d3"),
                            sexp(
                              al_sym("fadd"),
                              al_sym("d3"),
                              sexp(
                                al_sym("fmul"),
                                al_sym("qv"),
                                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("t3"), int64_t{0}))
                              )
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
                        sexp(al_sym("set!"), al_sym("t0"), sexp(al_sym("ptr+"), al_sym("t0"), int64_t{4})),
                        sexp(al_sym("set!"), al_sym("t1"), sexp(al_sym("ptr+"), al_sym("t1"), int64_t{4})),
                        sexp(al_sym("set!"), al_sym("t2"), sexp(al_sym("ptr+"), al_sym("t2"), int64_t{4})),
                        sexp(al_sym("set!"), al_sym("t3"), sexp(al_sym("ptr+"), al_sym("t3"), int64_t{4})),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0},
                    al_sym("d0")
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    sexp(al_sym("+"), al_sym("i"), int64_t{1}),
                    int64_t{8},
                    int64_t{0},
                    al_sym("d1")
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    sexp(al_sym("+"), al_sym("i"), int64_t{2}),
                    int64_t{8},
                    int64_t{0},
                    al_sym("d2")
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("op")),
                    sexp(al_sym("+"), al_sym("i"), int64_t{3}),
                    int64_t{8},
                    int64_t{0},
                    al_sym("d3")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("rowp"),
                sexp(al_sym("+"), al_sym("rowp"), sexp(al_sym("shl"), al_sym("rb4"), int64_t{2}))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rowp"))),
                  sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
                  sexp(
                    al_sym("a0"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("a1"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("da"), al_sym("f64"), sexp(al_sym("f"), 0.0))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
                  sexp(
                    al_sym("set!"),
                    al_sym("a0"),
                    sexp(
                      al_sym("vfma"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pa"),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pq"),
                        int64_t{0}
                      ),
                      al_sym("a0")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("a1"),
                    sexp(
                      al_sym("vfma"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pa"),
                        int64_t{32}
                      ),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                        al_sym("pq"),
                        int64_t{32}
                      ),
                      al_sym("a1")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("a0"),
                      sexp(
                        al_sym("vfma"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pa"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                          al_sym("pq"),
                          int64_t{0}
                        ),
                        al_sym("a0")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("sv"),
                      sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                      sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))
                    ),
                    sexp(
                      al_sym("wv"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(
                        al_sym("vadd"),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("vwiden"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                            al_sym("sv"),
                            int64_t{1}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("lo2"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("wv"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("hi2"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      sexp(
                        al_sym("vget"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("wv"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(al_sym("vzeroupper")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hv"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        sexp(al_sym("vadd"), al_sym("lo2"), al_sym("hi2"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("da"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
                  sexp(
                    al_sym("set!"),
                    al_sym("da"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("da"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("op")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0},
                  al_sym("da")
                )
              ),
              sexp(al_sym("set!"), al_sym("rowp"), sexp(al_sym("+"), al_sym("rowp"), al_sym("rb4"))),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_certify_sc() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_row_norm2_exact",
      sexp(sexp(al_sym("pr"), al_sym("i64")), sexp(al_sym("dim"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pr"))),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("f64"),
                sexp(
                  al_sym("f32->f64"),
                  sexp(al_sym("loadx"), al_sym("f32"), al_sym("p"), al_sym("k"), int64_t{4}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("fadd"), al_sym("acc"), sexp(al_sym("fmul"), al_sym("x"), al_sym("x")))
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_certify_slab_sc",
      sexp(
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64")),
        sexp(al_sym("chk_cos"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2})),
          sexp(al_sym("u"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("u"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("u"), al_sym("rbytes")))
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("n2"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("p"), al_sym("k"), int64_t{4}, int64_t{0})
                    )
                  ),
                  sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("and"), al_sym("b"), int64_t{2147483647}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">"), al_sym("ab"), int64_t{1317011456}),
                    sexp(al_sym("=="), al_sym("b"), int64_t{2147483648LL})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("x"),
                        al_sym("f64"),
                        sexp(
                          al_sym("f32->f64"),
                          sexp(al_sym("loadx"), al_sym("f32"), al_sym("p"), al_sym("k"), int64_t{4}, int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("n2"),
                      sexp(al_sym("fadd"), al_sym("n2"), sexp(al_sym("fmul"), al_sym("x"), al_sym("x")))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dim"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("f!="), al_sym("n2"), sexp(al_sym("f"), 1.0)),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("f!="), al_sym("n2"), al_sym("n2")),
                    sexp(al_sym("f<"), al_sym("n2"), sexp(al_sym("f"), 0.999999)),
                    sexp(al_sym("f>"), al_sym("n2"), sexp(al_sym("f"), 1.000001))
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("+"), al_sym("u"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_certify_simd() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_certify_slab",
      sexp(
        sexp(al_sym("fp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64")),
        sexp(al_sym("chk_cos"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("windows"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f32_certify_slab_sc",
            al_sym("fp"),
            al_sym("n"),
            al_sym("dim"),
            al_sym("chk_cos")
          )
        ),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("has"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("has"), int64_t{0}),
                sexp(al_sym("<"), al_sym("dim"), int64_t{8})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_f32_certify_slab_sc",
                al_sym("fp"),
                al_sym("n"),
                al_sym("dim"),
                al_sym("chk_cos")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("rbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2})),
                sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-8})),
                sexp(al_sym("u"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("u"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("row_addr"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("u"), al_sym("rbytes")))
                    ),
                    sexp(
                      al_sym("p"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("u"), al_sym("rbytes")))
                      )
                    ),
                    sexp(
                      al_sym("pos_lim"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(
                        al_sym("vbcast"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        int64_t{1317011456}
                      )
                    ),
                    sexp(
                      al_sym("sign_bit"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(
                        al_sym("vbcast"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        int64_t{-2147483648}
                      )
                    ),
                    sexp(
                      al_sym("min_p1"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(
                        al_sym("vbcast"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                        int64_t{-2147483647}
                      )
                    ),
                    sexp(
                      al_sym("bad"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                      sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i32"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("a0"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("a1"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
                    ),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("n2"), al_sym("f64"), sexp(al_sym("f"), 0.0))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("vi"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i32"), int64_t{8}),
                            al_sym("p"),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("bad"),
                        sexp(
                          al_sym("vor"),
                          al_sym("bad"),
                          sexp(
                            al_sym("vor"),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("vgt"), al_sym("vi"), al_sym("pos_lim")),
                              sexp(
                                al_sym("vgt"),
                                sexp(al_sym("vxor"), al_sym("vi"), al_sym("sign_bit")),
                                al_sym("pos_lim")
                              )
                            ),
                            sexp(al_sym("vgt"), al_sym("min_p1"), al_sym("vi"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("vf0"),
                              sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                              sexp(
                                al_sym("vwiden"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                                  al_sym("p"),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("vf1"),
                              sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                              sexp(
                                al_sym("vwiden"),
                                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("f32"), int64_t{4}),
                                  al_sym("p"),
                                  int64_t{16}
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("a0"),
                            sexp(al_sym("vfma"), al_sym("vf0"), al_sym("vf0"), al_sym("a0"))
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("a1"),
                            sexp(al_sym("vfma"), al_sym("vf1"), al_sym("vf1"), al_sym("a1"))
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("vmask"), al_sym("bad")), int64_t{0}),
                    sexp(al_sym("progn"), sexp(al_sym("vzeroupper")), sexp(al_sym("ret"), int64_t{0}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("wv"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                          sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))
                        ),
                        sexp(
                          al_sym("lo2"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("wv"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("hi2"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          sexp(
                            al_sym("vget"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("wv"),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(al_sym("vzeroupper")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hv"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            sexp(al_sym("vadd"), al_sym("lo2"), al_sym("hi2"))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("n2"),
                          sexp(
                            al_sym("fadd"),
                            sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                            sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("vzeroupper"))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("b"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{0})
                          )
                        ),
                        sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("and"), al_sym("b"), int64_t{2147483647}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym(">"), al_sym("ab"), int64_t{1317011456}),
                          sexp(al_sym("=="), al_sym("b"), int64_t{2147483648LL})
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("x"),
                              al_sym("f64"),
                              sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("p"), int64_t{0}))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("n2"),
                            sexp(al_sym("fadd"), al_sym("n2"), sexp(al_sym("fmul"), al_sym("x"), al_sym("x")))
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{4})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("eps"),
                          al_sym("f64"),
                          sexp(
                            al_sym("fadd"),
                            sexp(al_sym("f"), 1.0e-9),
                            sexp(
                              al_sym("fmul"),
                              sexp(al_sym("i64->f64"), al_sym("dim")),
                              sexp(al_sym("f"), 1.0e-13)
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("f!="), al_sym("n2"), al_sym("n2")),
                          sexp(
                            al_sym("f<"),
                            al_sym("n2"),
                            sexp(al_sym("fsub"), sexp(al_sym("f"), 0.999999), al_sym("eps"))
                          ),
                          sexp(
                            al_sym("f>"),
                            al_sym("n2"),
                            sexp(al_sym("fadd"), sexp(al_sym("f"), 1.000001), al_sym("eps"))
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("f<"),
                            al_sym("n2"),
                            sexp(al_sym("fadd"), sexp(al_sym("f"), 0.999999), al_sym("eps"))
                          ),
                          sexp(
                            al_sym("f>"),
                            al_sym("n2"),
                            sexp(al_sym("fsub"), sexp(al_sym("f"), 1.000001), al_sym("eps"))
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("en2"),
                              al_sym("f64"),
                              sexp(al_sym("call"), "rt_w1d_f32_row_norm2_exact", al_sym("row_addr"), al_sym("dim"))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("f!="), al_sym("en2"), al_sym("en2")),
                              sexp(al_sym("f<"), al_sym("en2"), sexp(al_sym("f"), 0.999999)),
                              sexp(al_sym("f>"), al_sym("en2"), sexp(al_sym("f"), 1.000001))
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("+"), al_sym("u"), int64_t{1}))
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("dim"), int64_t{4}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_f32_certify_slab_sc",
              al_sym("fp"),
              al_sym("n"),
              al_sym("dim"),
              al_sym("chk_cos")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("rbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2})),
              sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-4})),
              sexp(al_sym("u"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("u"), al_sym("n")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("row_addr"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("u"), al_sym("rbytes")))
                  ),
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("u"), al_sym("rbytes")))
                    )
                  ),
                  sexp(
                    al_sym("pos_lim"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    sexp(
                      al_sym("vbcast"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      int64_t{1317011456}
                    )
                  ),
                  sexp(
                    al_sym("sign_bit"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    sexp(
                      al_sym("vbcast"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      int64_t{-2147483648}
                    )
                  ),
                  sexp(
                    al_sym("min_p1"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    sexp(
                      al_sym("vbcast"),
                      sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                      int64_t{-2147483647}
                    )
                  ),
                  sexp(
                    al_sym("bad"),
                    sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("i32"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("a0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("a1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("n2"), al_sym("f64"), sexp(al_sym("f"), 0.0))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("lim4")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("vi"),
                        sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i32"), int64_t{4}),
                          al_sym("p"),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("bad"),
                      sexp(
                        al_sym("vor"),
                        al_sym("bad"),
                        sexp(
                          al_sym("vor"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("vgt"), al_sym("vi"), al_sym("pos_lim")),
                            sexp(
                              al_sym("vgt"),
                              sexp(al_sym("vxor"), al_sym("vi"), al_sym("sign_bit")),
                              al_sym("pos_lim")
                            )
                          ),
                          sexp(al_sym("vgt"), al_sym("min_p1"), al_sym("vi"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("vf0"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            sexp(
                              al_sym("vwiden"),
                              sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                                al_sym("p"),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("vf1"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            sexp(
                              al_sym("vwiden"),
                              sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("f32"), int64_t{2}),
                                al_sym("p"),
                                int64_t{8}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("a0"),
                          sexp(al_sym("vfma"), al_sym("vf0"), al_sym("vf0"), al_sym("a0"))
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("a1"),
                          sexp(al_sym("vfma"), al_sym("vf1"), al_sym("vf1"), al_sym("a1"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("zext"), al_sym("i64"), sexp(al_sym("vred"), al_sym("or"), al_sym("bad"))),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hv"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("n2"),
                      sexp(
                        al_sym("fadd"),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{0}),
                        sexp(al_sym("vget"), al_sym("f64"), al_sym("hv"), int64_t{1})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{0})
                        )
                      ),
                      sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("and"), al_sym("b"), int64_t{2147483647}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym(">"), al_sym("ab"), int64_t{1317011456}),
                        sexp(al_sym("=="), al_sym("b"), int64_t{2147483648LL})
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("x"),
                            al_sym("f64"),
                            sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("p"), int64_t{0}))
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("n2"),
                          sexp(al_sym("fadd"), al_sym("n2"), sexp(al_sym("fmul"), al_sym("x"), al_sym("x")))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{4})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eps"),
                        al_sym("f64"),
                        sexp(
                          al_sym("fadd"),
                          sexp(al_sym("f"), 1.0e-9),
                          sexp(
                            al_sym("fmul"),
                            sexp(al_sym("i64->f64"), al_sym("dim")),
                            sexp(al_sym("f"), 1.0e-13)
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("f!="), al_sym("n2"), al_sym("n2")),
                        sexp(
                          al_sym("f<"),
                          al_sym("n2"),
                          sexp(al_sym("fsub"), sexp(al_sym("f"), 0.999999), al_sym("eps"))
                        ),
                        sexp(
                          al_sym("f>"),
                          al_sym("n2"),
                          sexp(al_sym("fadd"), sexp(al_sym("f"), 1.000001), al_sym("eps"))
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("f<"),
                          al_sym("n2"),
                          sexp(al_sym("fadd"), sexp(al_sym("f"), 0.999999), al_sym("eps"))
                        ),
                        sexp(
                          al_sym("f>"),
                          al_sym("n2"),
                          sexp(al_sym("fsub"), sexp(al_sym("f"), 1.000001), al_sym("eps"))
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("en2"),
                            al_sym("f64"),
                            sexp(al_sym("call"), "rt_w1d_f32_row_norm2_exact", al_sym("row_addr"), al_sym("dim"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("f!="), al_sym("en2"), al_sym("en2")),
                            sexp(al_sym("f<"), al_sym("en2"), sexp(al_sym("f"), 0.999999)),
                            sexp(al_sym("f>"), al_sym("en2"), sexp(al_sym("f"), 1.000001))
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("+"), al_sym("u"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_f32_certify_slab_sc",
            al_sym("fp"),
            al_sym("n"),
            al_sym("dim"),
            al_sym("chk_cos")
          )
        )
      )
    )
  );
}

/// Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_certify_api() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_ext_bytes_f32_certify_slab",
      sexp(
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("n_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("cos_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("eb"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bo_v"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dim_v"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cos_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                al_sym("wb"),
                sexp(al_sym("or"), al_sym("wn"), sexp(al_sym("or"), al_sym("wd"), al_sym("wc")))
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
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("bo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3})),
              sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
              sexp(al_sym("dim"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
              sexp(al_sym("chk_cos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wc"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("bo"), int64_t{0}),
                sexp(al_sym(">"), al_sym("bo"), al_sym("blen")),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dim"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dim"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("avail"), al_sym("i64"), sexp(al_sym("-"), al_sym("blen"), al_sym("bo"))),
                  sexp(al_sym("rbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("dim"), int64_t{2}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("n"), sexp(al_sym("udiv"), al_sym("avail"), al_sym("rbytes"))),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("*"),
                    al_sym("n"),
                    sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{3}), int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dim"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("chk_cos"), int64_t{0}),
                  sexp(nullptr),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_f32_certify_slab",
                  sexp(al_sym("+"), al_sym("base"), al_sym("bo")),
                  al_sym("n"),
                  al_sym("dim"),
                  al_sym("chk_cos")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    )
  );
}

/// Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_beam_heaps() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_res_up",
      sexp(
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pkb"), al_sym("i64")),
        sexp(al_sym("j0"), al_sym("i64")),
        sexp(al_sym("d"), al_sym("f64")),
        sexp(al_sym("u"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
          sexp(al_sym("pkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkb"))),
          sexp(
            al_sym("upk"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              al_sym("pkp"),
              sexp(al_sym("*"), al_sym("u"), int64_t{24})
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), al_sym("j0")),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("go"), int64_t{0}),
            sexp(al_sym(">"), al_sym("j"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("par"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("j"), int64_t{1}), int64_t{1})
              ),
              sexp(
                al_sym("pd"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("par"),
                  int64_t{16},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("pu"),
                al_sym("i64"),
                sexp(
                  al_sym("f64->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("p"),
                    al_sym("par"),
                    int64_t{16},
                    int64_t{8}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("f>"), al_sym("d"), al_sym("pd")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("f=="), al_sym("d"), al_sym("pd")),
                  sexp(
                    al_sym(">"),
                    al_sym("upk"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("pkp"),
                      sexp(al_sym("*"), al_sym("pu"), int64_t{24})
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("j"),
                  int64_t{16},
                  int64_t{0},
                  al_sym("pd")
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("j"),
                  int64_t{16},
                  int64_t{8},
                  sexp(al_sym("i64->f64"), al_sym("pu"))
                ),
                sexp(al_sym("set!"), al_sym("j"), al_sym("par"))
              ),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{0},
          al_sym("d")
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{8},
          sexp(al_sym("i64->f64"), al_sym("u"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_res_down",
      sexp(
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("pkb"), al_sym("i64")),
        sexp(al_sym("rn"), al_sym("i64")),
        sexp(al_sym("j0"), al_sym("i64")),
        sexp(al_sym("d"), al_sym("f64")),
        sexp(al_sym("u"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
          sexp(al_sym("pkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkb"))),
          sexp(
            al_sym("upk"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              al_sym("pkp"),
              sexp(al_sym("*"), al_sym("u"), int64_t{24})
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), al_sym("j0")),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("l"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("l"), al_sym("rn")),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("+"), al_sym("l"), int64_t{1})),
                  sexp(
                    al_sym("bd"),
                    al_sym("f64"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("l"), int64_t{16}, int64_t{0})
                  ),
                  sexp(
                    al_sym("bu"),
                    al_sym("i64"),
                    sexp(
                      al_sym("f64->i64"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("l"), int64_t{16}, int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("bpk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("pkp"),
                      sexp(al_sym("*"), al_sym("bu"), int64_t{24})
                    )
                  ),
                  sexp(al_sym("bi"), al_sym("i64"), al_sym("l"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("r"), al_sym("rn")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("rd"),
                        al_sym("f64"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("r"), int64_t{16}, int64_t{0})
                      ),
                      sexp(
                        al_sym("ru"),
                        al_sym("i64"),
                        sexp(
                          al_sym("f64->i64"),
                          sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("r"), int64_t{16}, int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("rpk"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("pkp"),
                          sexp(al_sym("*"), al_sym("ru"), int64_t{24})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("f>"), al_sym("rd"), al_sym("bd")),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("f=="), al_sym("rd"), al_sym("bd")),
                          sexp(al_sym(">"), al_sym("rpk"), al_sym("bpk"))
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("bd"), al_sym("rd")),
                        sexp(al_sym("set!"), al_sym("bu"), al_sym("ru")),
                        sexp(al_sym("set!"), al_sym("bpk"), al_sym("rpk")),
                        sexp(al_sym("set!"), al_sym("bi"), al_sym("r"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("f>"), al_sym("bd"), al_sym("d")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("f=="), al_sym("bd"), al_sym("d")),
                      sexp(al_sym(">"), al_sym("bpk"), al_sym("upk"))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("p"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{0},
                      al_sym("bd")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("p"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{8},
                      sexp(al_sym("i64->f64"), al_sym("bu"))
                    ),
                    sexp(al_sym("set!"), al_sym("j"), al_sym("bi"))
                  ),
                  sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{0},
          al_sym("d")
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{8},
          sexp(al_sym("i64->f64"), al_sym("u"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_cand_up",
      sexp(
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("pkb"), al_sym("i64")),
        sexp(al_sym("j0"), al_sym("i64")),
        sexp(al_sym("d"), al_sym("f64")),
        sexp(al_sym("u"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cp"))),
          sexp(al_sym("pkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkb"))),
          sexp(
            al_sym("upk"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              al_sym("pkp"),
              sexp(al_sym("*"), al_sym("u"), int64_t{24})
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), al_sym("j0")),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("go"), int64_t{0}),
            sexp(al_sym(">"), al_sym("j"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("par"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("j"), int64_t{1}), int64_t{1})
              ),
              sexp(
                al_sym("pd"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("par"),
                  int64_t{16},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("pu"),
                al_sym("i64"),
                sexp(
                  al_sym("f64->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("p"),
                    al_sym("par"),
                    int64_t{16},
                    int64_t{8}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("f<"), al_sym("d"), al_sym("pd")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("f=="), al_sym("d"), al_sym("pd")),
                  sexp(
                    al_sym("<"),
                    al_sym("upk"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("pkp"),
                      sexp(al_sym("*"), al_sym("pu"), int64_t{24})
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("j"),
                  int64_t{16},
                  int64_t{0},
                  al_sym("pd")
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("f64"),
                  al_sym("p"),
                  al_sym("j"),
                  int64_t{16},
                  int64_t{8},
                  sexp(al_sym("i64->f64"), al_sym("pu"))
                ),
                sexp(al_sym("set!"), al_sym("j"), al_sym("par"))
              ),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{0},
          al_sym("d")
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{8},
          sexp(al_sym("i64->f64"), al_sym("u"))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_cand_down",
      sexp(
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("pkb"), al_sym("i64")),
        sexp(al_sym("cn"), al_sym("i64")),
        sexp(al_sym("j0"), al_sym("i64")),
        sexp(al_sym("d"), al_sym("f64")),
        sexp(al_sym("u"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cp"))),
          sexp(al_sym("pkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkb"))),
          sexp(
            al_sym("upk"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              al_sym("pkp"),
              sexp(al_sym("*"), al_sym("u"), int64_t{24})
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), al_sym("j0")),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("l"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{1}), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("l"), al_sym("cn")),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("+"), al_sym("l"), int64_t{1})),
                  sexp(
                    al_sym("bd"),
                    al_sym("f64"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("l"), int64_t{16}, int64_t{0})
                  ),
                  sexp(
                    al_sym("bu"),
                    al_sym("i64"),
                    sexp(
                      al_sym("f64->i64"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("l"), int64_t{16}, int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("bpk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("pkp"),
                      sexp(al_sym("*"), al_sym("bu"), int64_t{24})
                    )
                  ),
                  sexp(al_sym("bi"), al_sym("i64"), al_sym("l"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("r"), al_sym("cn")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("rd"),
                        al_sym("f64"),
                        sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("r"), int64_t{16}, int64_t{0})
                      ),
                      sexp(
                        al_sym("ru"),
                        al_sym("i64"),
                        sexp(
                          al_sym("f64->i64"),
                          sexp(al_sym("loadx"), al_sym("f64"), al_sym("p"), al_sym("r"), int64_t{16}, int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("rpk"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("pkp"),
                          sexp(al_sym("*"), al_sym("ru"), int64_t{24})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("f<"), al_sym("rd"), al_sym("bd")),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("f=="), al_sym("rd"), al_sym("bd")),
                          sexp(al_sym("<"), al_sym("rpk"), al_sym("bpk"))
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("bd"), al_sym("rd")),
                        sexp(al_sym("set!"), al_sym("bu"), al_sym("ru")),
                        sexp(al_sym("set!"), al_sym("bpk"), al_sym("rpk")),
                        sexp(al_sym("set!"), al_sym("bi"), al_sym("r"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("f<"), al_sym("bd"), al_sym("d")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("f=="), al_sym("bd"), al_sym("d")),
                      sexp(al_sym("<"), al_sym("bpk"), al_sym("upk"))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("p"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{0},
                      al_sym("bd")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("p"),
                      al_sym("j"),
                      int64_t{16},
                      int64_t{8},
                      sexp(al_sym("i64->f64"), al_sym("bu"))
                    ),
                    sexp(al_sym("set!"), al_sym("j"), al_sym("bi"))
                  ),
                  sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{0},
          al_sym("d")
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          al_sym("p"),
          al_sym("j"),
          int64_t{16},
          int64_t{8},
          sexp(al_sym("i64->f64"), al_sym("u"))
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_beam_run() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_beam_stamp",
      sexp(
        sexp(al_sym("nbrp"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("visp"), al_sym("i64")),
        sexp(al_sym("idp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("nbrp"))),
          sexp(al_sym("vp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("visp"))),
          sexp(al_sym("ip"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("idp"))),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("np"), al_sym("i"), int64_t{4}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                sexp(al_sym(">="), al_sym("v"), al_sym("n"))
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("v"), int64_t{6})),
                sexp(
                  al_sym("bit"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("v"), int64_t{63}))
                ),
                sexp(
                  al_sym("old"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("vp"), al_sym("wi"), int64_t{8}, int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("old"), al_sym("bit")), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    al_sym("vp"),
                    al_sym("wi"),
                    int64_t{8},
                    int64_t{0},
                    sexp(al_sym("or"), al_sym("old"), al_sym("bit"))
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i32"),
                    al_sym("ip"),
                    al_sym("w"),
                    int64_t{4},
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
                  ),
                  sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{1}))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("w"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_beam_merge",
      sexp(
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("pkb"), al_sym("i64")),
        sexp(al_sym("ef"), al_sym("i64")),
        sexp(al_sym("ccap"), al_sym("i64")),
        sexp(al_sym("rn0"), al_sym("i64")),
        sexp(al_sym("cn0"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("idp"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rn"), al_sym("i64"), al_sym("rn0")),
          sexp(al_sym("cn"), al_sym("i64"), al_sym("cn0")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("w")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dv"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("bp")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("idp")),
                    al_sym("i"),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("wd"),
                al_sym("f64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rn"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0}),
                  sexp(al_sym("f"), 1.0e+300)
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("f=="), al_sym("dv"), al_sym("dv")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("rn"), al_sym("ef")),
                  sexp(al_sym("f<="), al_sym("dv"), al_sym("wd"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cn"), al_sym("ccap")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_eb_cand_up",
                      al_sym("cp"),
                      al_sym("pkb"),
                      al_sym("cn"),
                      al_sym("dv"),
                      al_sym("v")
                    ),
                    sexp(al_sym("set!"), al_sym("cn"), sexp(al_sym("+"), al_sym("cn"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rn"), al_sym("ef")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_eb_res_up",
                      al_sym("rp"),
                      al_sym("pkb"),
                      al_sym("rn"),
                      al_sym("dv"),
                      al_sym("v")
                    ),
                    sexp(al_sym("set!"), al_sym("rn"), sexp(al_sym("+"), al_sym("rn"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("wu"),
                        al_sym("i64"),
                        sexp(
                          al_sym("f64->i64"),
                          sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("wpk"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkb")),
                          sexp(al_sym("*"), al_sym("wu"), int64_t{24})
                        )
                      ),
                      sexp(
                        al_sym("vpk"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkb")),
                          sexp(al_sym("*"), al_sym("v"), int64_t{24})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("f<"), al_sym("dv"), al_sym("wd")),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("f=="), al_sym("dv"), al_sym("wd")),
                          sexp(al_sym("<"), al_sym("vpk"), al_sym("wpk"))
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_eb_res_down",
                        al_sym("rp"),
                        al_sym("pkb"),
                        al_sym("rn"),
                        int64_t{0},
                        al_sym("dv"),
                        al_sym("v")
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("rn"), int64_t{32}), al_sym("cn"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_beam_run",
      sexp(
        sexp(al_sym("wq"), al_sym("i64")),
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("wm"), al_sym("i64")),
        sexp(al_sym("ws"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
          ),
          sexp(
            al_sym("ids"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2048}))
          ),
          sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("+"), al_sym("wm"), int64_t{11})),
          sexp(al_sym("sa"), al_sym("i64"), sexp(al_sym("+"), al_sym("ws"), int64_t{11})),
          sexp(
            al_sym("vecb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{0})
            )
          ),
          sexp(
            al_sym("dim"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{8})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{16})
          ),
          sexp(
            al_sym("opos"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{24})
            )
          ),
          sexp(
            al_sym("npos"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{32})
            )
          ),
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{40})
          ),
          sexp(
            al_sym("pkb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{48})
            )
          ),
          sexp(
            al_sym("su"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{56})
          ),
          sexp(
            al_sym("ef"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ma")), int64_t{64})
          ),
          sexp(
            al_sym("ccap"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16})
            )
          ),
          sexp(al_sym("rp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sa"), int64_t{32})),
          sexp(
            al_sym("cp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("rp"), sexp(al_sym("shl"), al_sym("ef"), int64_t{4}))
          ),
          sexp(
            al_sym("vp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("cp"), sexp(al_sym("shl"), al_sym("ccap"), int64_t{4}))
          ),
          sexp(
            al_sym("vw"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("n"), int64_t{63}), int64_t{6})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(al_sym("z"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rn"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("cn"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("+"),
                al_sym("vw"),
                sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{4}), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("z"), al_sym("vw")),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("vp")),
            al_sym("z"),
            int64_t{8},
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{1}))
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("vp")),
          sexp(al_sym("shr"), al_sym("su"), int64_t{6}),
          int64_t{8},
          int64_t{0},
          sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("su"), int64_t{63}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("ids")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("su"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_f32_dots",
          sexp(al_sym("+"), al_sym("wq"), int64_t{11}),
          al_sym("vecb"),
          al_sym("dim"),
          al_sym("dim"),
          al_sym("ids"),
          int64_t{0},
          int64_t{1},
          al_sym("buf")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sd"),
              al_sym("f64"),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("buf")), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("rp")),
            int64_t{0},
            al_sym("sd")
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("rp")),
            int64_t{8},
            sexp(al_sym("i64->f64"), al_sym("su"))
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("cp")),
            int64_t{0},
            al_sym("sd")
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("cp")),
            int64_t{8},
            sexp(al_sym("i64->f64"), al_sym("su"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("go"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cn"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cd"),
                al_sym("f64"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
              ),
              sexp(
                al_sym("cu"),
                al_sym("i64"),
                sexp(
                  al_sym("f64->i64"),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("rn"), al_sym("ef")),
                sexp(
                  al_sym("f>"),
                  al_sym("cd"),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("cn"), sexp(al_sym("-"), al_sym("cn"), int64_t{1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("cn"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_eb_cand_down",
                    al_sym("cp"),
                    al_sym("pkb"),
                    al_sym("cn"),
                    int64_t{0},
                    sexp(
                      al_sym("loadx"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("cp")),
                      al_sym("cn"),
                      int64_t{16},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("f64->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("f64"),
                        sexp(al_sym("i64->ptr"), al_sym("cp")),
                        al_sym("cn"),
                        int64_t{16},
                        int64_t{8}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("o0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("opos")),
                          al_sym("cu"),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("o1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("opos")),
                          sexp(al_sym("+"), al_sym("cu"), int64_t{1}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("pos"), al_sym("i64"), al_sym("o0"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">"), al_sym("o0"), al_sym("o1")),
                      sexp(al_sym(">"), al_sym("o1"), al_sym("e0"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_prim_oob"),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("pos"), al_sym("o1")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("o1"), al_sym("pos"))),
                        sexp(
                          al_sym("ck"),
                          al_sym("i64"),
                          sexp(
                            al_sym("select"),
                            sexp(al_sym(">"), al_sym("rem"), int64_t{512}),
                            int64_t{512},
                            al_sym("rem")
                          )
                        ),
                        sexp(
                          al_sym("w"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_eb_beam_stamp",
                            sexp(al_sym("+"), al_sym("npos"), sexp(al_sym("shl"), al_sym("pos"), int64_t{2})),
                            al_sym("ck"),
                            al_sym("vp"),
                            al_sym("ids"),
                            al_sym("n")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_prim_oob"),
                          sexp(al_sym("ret"), int64_t{0})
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
                            int64_t{1},
                            sexp(
                              al_sym("*"),
                              al_sym("ck"),
                              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("dim"), int64_t{4}), int64_t{1})
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("w"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{0})),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_f32_dots",
                            sexp(al_sym("+"), al_sym("wq"), int64_t{11}),
                            al_sym("vecb"),
                            al_sym("dim"),
                            al_sym("dim"),
                            al_sym("ids"),
                            int64_t{0},
                            al_sym("w"),
                            al_sym("buf")
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("rc"),
                            sexp(
                              al_sym("call"),
                              "rt_w1d_eb_beam_merge",
                              al_sym("rp"),
                              al_sym("cp"),
                              al_sym("pkb"),
                              al_sym("ef"),
                              al_sym("ccap"),
                              al_sym("rn"),
                              al_sym("cn"),
                              al_sym("buf"),
                              al_sym("ids"),
                              al_sym("w")
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("rn"), sexp(al_sym("shr"), al_sym("rc"), int64_t{32})),
                          sexp(
                            al_sym("set!"),
                            al_sym("cn"),
                            sexp(al_sym("and"), al_sym("rc"), int64_t{4294967295LL})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{512}))
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("-"), al_sym("rn"), int64_t{1}))),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("td"),
                  al_sym("f64"),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{0})
                ),
                sexp(
                  al_sym("tu"),
                  al_sym("f64"),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{8})
                ),
                sexp(
                  al_sym("md"),
                  al_sym("f64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("rp")),
                    al_sym("m"),
                    int64_t{16},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("mu"),
                  al_sym("i64"),
                  sexp(
                    al_sym("f64->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("rp")),
                      al_sym("m"),
                      int64_t{16},
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("rp")),
                al_sym("m"),
                int64_t{16},
                int64_t{0},
                al_sym("td")
              ),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("rp")),
                al_sym("m"),
                int64_t{16},
                int64_t{8},
                al_sym("tu")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_eb_res_down",
                al_sym("rp"),
                al_sym("pkb"),
                al_sym("m"),
                int64_t{0},
                al_sym("md"),
                al_sym("mu")
              )
            ),
            sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{0},
          sexp(al_sym("i64->f64"), al_sym("rn"))
        ),
        sexp(
          al_sym("store"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{8},
          sexp(al_sym("f"), 0.0)
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Complete routine list merged into `xa-air-rt-w1d-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_siv_routines() {
  return xa_air_rt_flatten_data(
    al_list(
      xa_air_rt_w1d_siv_core(),
      xa_air_rt_w1d_siv_drivers(),
      xa_air_rt_w1d_sslot_core(),
      xa_air_rt_w1d_sslot_read(),
      xa_air_rt_w1d_sslot_hmac_core(),
      xa_air_rt_w1d_sslot_builtins(),
      xa_air_rt_w1d_sslot_gcm_sync(),
      xa_air_rt_w1d_sslot_gcm_cache(),
      xa_air_rt_w1d_sslot_gcm_acq(),
      xa_air_rt_w1d_sslot_aead(),
      xa_air_rt_w1d_sslot_aead_into(),
      xa_air_rt_w1d_sslot_tls13_core(),
      xa_air_rt_w1d_sslot_tls13_ops(),
      xa_air_rt_w1d_sslot_kdf(),
      xa_air_rt_w1d_keccak_avx512(),
      xa_air_rt_w1d_ext_bytes_core(),
      xa_air_rt_w1d_ext_bytes_ops(),
      xa_air_rt_w1d_ext_bytes_ops_b(),
      xa_air_rt_w1d_ext_bytes_f32_dot_simd(),
      xa_air_rt_w1d_ext_bytes_f32_l2_simd(),
      xa_air_rt_w1d_ext_bytes_f32_api(),
      xa_air_rt_w1d_ext_bytes_f32_batch_api(),
      xa_air_rt_w1d_f32_dots_seq_x64(),
      xa_air_rt_w1d_ext_bytes_f32_certify_sc(),
      xa_air_rt_w1d_ext_bytes_f32_certify_simd(),
      xa_air_rt_w1d_ext_bytes_f32_certify_api(),
      xa_air_rt_w1d_ext_bytes_f32_beam_heaps(),
      xa_air_rt_w1d_ext_bytes_f32_beam_run(),
      xa_air_rt_w1d_ext_bytes_f32_beam_api(),
      xa_air_rt_w1d_ext_bytes_prescan()
    ),
    nullptr
  );
}

