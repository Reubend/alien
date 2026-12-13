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

/// Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message.
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_data() {
  return sexp(
    sexp(
      al_sym("data"),
      "rt_d_modexp_hw_flags",
      "raw",
      sexp(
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
      "rt_d_modexp_bad",
      "string",
      "bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n"
    )
  );
}

/// Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves.
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_nonx64_stubs() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_modexp_hw_probe",
      sexp(sexp(al_sym("dummy"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_mont_mul_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_mont_sqr_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_mont_gather_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("tblp"), al_sym("i64")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_mont_rmodn_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_p384_mont_mul_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_p384_mont_sq_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_p384_add_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_p384_sub_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_p384_lookup_hw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_mul_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_hw_flags",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_modexp_hw_flags"))
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("f"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("call"), "rt_modexp_hw_probe", int64_t{0}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("v")),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_mont_mul_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("n"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp"))),
          sexp(true, al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(
            al_sym("n0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tp")),
              int64_t{1040}
            )
          ),
          sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("z"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("z"), al_sym("nb")),
          sexp(al_sym("store"), al_sym("i64"), true, al_sym("z"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bi"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("aj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("j"))
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("aj"), al_sym("bi"))),
                  sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("aj"), al_sym("bi"))),
                  sexp(
                    al_sym("tj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, al_sym("j"))
                  ),
                  sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("tj"), al_sym("lo"))),
                  sexp(
                    al_sym("c1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s1"), al_sym("tj")),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("c"))),
                  sexp(
                    al_sym("c2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), true, al_sym("j"), al_sym("s2")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(al_sym("+"), al_sym("hi"), sexp(al_sym("+"), al_sym("c1"), al_sym("c2")))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tn"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, al_sym("nb"))
                ),
                sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("+"), al_sym("tn"), al_sym("c")))
              ),
              sexp(al_sym("store"), al_sym("i64"), true, al_sym("nb"), al_sym("s3")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                sexp(al_sym("+"), al_sym("nb"), int64_t{8}),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s3"), al_sym("tn")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("*"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{0}), al_sym("n0"))
              ),
              sexp(
                al_sym("n0w"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("n"), int64_t{0})
              ),
              sexp(al_sym("lo0"), al_sym("i64"), sexp(al_sym("*"), al_sym("m"), al_sym("n0w"))),
              sexp(al_sym("hi0"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("m"), al_sym("n0w"))),
              sexp(
                al_sym("s0"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{0}), al_sym("lo0"))
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("hi0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s0"), al_sym("lo0")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("j"), al_sym("i64"), int64_t{8})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("n"), al_sym("j"))
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("m"), al_sym("nj"))),
                  sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("m"), al_sym("nj"))),
                  sexp(
                    al_sym("tj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, al_sym("j"))
                  ),
                  sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("tj"), al_sym("lo"))),
                  sexp(
                    al_sym("c1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s1"), al_sym("tj")),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("c"))),
                  sexp(
                    al_sym("c2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  true,
                  sexp(al_sym("-"), al_sym("j"), int64_t{8}),
                  al_sym("s2")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(al_sym("+"), al_sym("hi"), sexp(al_sym("+"), al_sym("c1"), al_sym("c2")))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tn"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, al_sym("nb"))
                ),
                sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("+"), al_sym("tn"), al_sym("c"))),
                sexp(
                  al_sym("c3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s3"), al_sym("tn")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                sexp(al_sym("-"), al_sym("nb"), int64_t{8}),
                al_sym("s3")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                al_sym("nb"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), true, sexp(al_sym("+"), al_sym("nb"), int64_t{8})),
                  al_sym("c3")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("bor"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tj"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, al_sym("j"))
                ),
                sexp(
                  al_sym("nj"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("n"), al_sym("j"))
                ),
                sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("tj"), al_sym("nj"))),
                sexp(
                  al_sym("b1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("tj"), al_sym("nj")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1"), al_sym("bor"))),
                sexp(
                  al_sym("b2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("d1"), al_sym("bor")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("j"), al_sym("d2")),
              sexp(al_sym("set!"), al_sym("bor"), sexp(al_sym("or"), al_sym("b1"), al_sym("b2")))
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("keep"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("u<"),
                      sexp(al_sym("load"), al_sym("i64"), true, al_sym("nb")),
                      al_sym("bor")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("nb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tv"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, al_sym("k"))
                  ),
                  sexp(
                    al_sym("dv"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("k"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("d"),
                  al_sym("k"),
                  sexp(
                    al_sym("xor"),
                    al_sym("dv"),
                    sexp(al_sym("and"), al_sym("keep"), sexp(al_sym("xor"), al_sym("tv"), al_sym("dv")))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_mont_mul",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{2}), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_mont_mul_hw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp"),
          al_sym("sb"),
          sexp(al_sym("+"), al_sym("sb"), int64_t{3072}),
          al_sym("nl")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_mont_mul_sw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp"),
          al_sym("sb"),
          sexp(al_sym("+"), al_sym("sb"), int64_t{3072}),
          al_sym("nl")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_mont_sqr_n",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{2}), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_mont_sqr_hw",
          al_sym("dp"),
          al_sym("dp"),
          al_sym("sb"),
          sexp(al_sym("+"), al_sym("sb"), int64_t{3072}),
          al_sym("nl"),
          al_sym("cnt")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_mont_mul_sw",
              al_sym("dp"),
              al_sym("dp"),
              al_sym("dp"),
              al_sym("sb"),
              sexp(al_sym("+"), al_sym("sb"), int64_t{3072}),
              al_sym("nl")
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    )
  );
}

/// Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_arith_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_dbl_mod",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tmp_p"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("n"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tmp_p"))),
          sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("carry"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("bor"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("j"))
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("x"), int64_t{1}), al_sym("carry"))
              ),
              sexp(
                al_sym("nj"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("n"), al_sym("j"))
              ),
              sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("y"), al_sym("nj"))),
              sexp(
                al_sym("b1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("y"), al_sym("nj")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1"), al_sym("bor"))),
              sexp(
                al_sym("b2"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("d1"), al_sym("bor")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("shr"), al_sym("x"), int64_t{63})),
            sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("j"), al_sym("y")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("j"), al_sym("d2")),
            sexp(al_sym("set!"), al_sym("bor"), sexp(al_sym("or"), al_sym("b1"), al_sym("b2")))
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("keep"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("carry"), al_sym("bor")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("nb")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("xv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("k"))
                ),
                sexp(
                  al_sym("uv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), al_sym("k"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                al_sym("k"),
                sexp(
                  al_sym("xor"),
                  al_sym("uv"),
                  sexp(al_sym("and"), al_sym("keep"), sexp(al_sym("xor"), al_sym("xv"), al_sym("uv")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_add_mod",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("tmp_p"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("n"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tmp_p"))),
          sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("carry"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("bor"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("aj"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("j"))
              ),
              sexp(
                al_sym("bj"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("j"))
              ),
              sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("aj"), al_sym("bj"))),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s1"), al_sym("aj")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("carry"))),
              sexp(
                al_sym("c2"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("nj"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("n"), al_sym("j"))
              ),
              sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("s2"), al_sym("nj"))),
              sexp(
                al_sym("b1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s2"), al_sym("nj")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1"), al_sym("bor"))),
              sexp(
                al_sym("b2"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("d1"), al_sym("bor")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("j"), al_sym("s2")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("j"), al_sym("d2")),
            sexp(al_sym("set!"), al_sym("carry"), sexp(al_sym("or"), al_sym("c1"), al_sym("c2"))),
            sexp(al_sym("set!"), al_sym("bor"), sexp(al_sym("or"), al_sym("b1"), al_sym("b2")))
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("keep"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("carry"), al_sym("bor")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("nb")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("k"))
                ),
                sexp(
                  al_sym("uv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), al_sym("k"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                al_sym("k"),
                sexp(
                  al_sym("xor"),
                  al_sym("uv"),
                  sexp(al_sym("and"), al_sym("keep"), sexp(al_sym("xor"), al_sym("sv"), al_sym("uv")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
          )
        )
      )
    )
  );
}

/// Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_io_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_unpack_be",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("blen"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
          sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("j"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("blen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bv"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("s"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("blen"), int64_t{1}), al_sym("k"))
                  )
                )
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("k"), int64_t{3}), int64_t{3})
              ),
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("k"), int64_t{7}), int64_t{3})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              al_sym("off"),
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("off")),
                sexp(al_sym("shl"), al_sym("bv"), al_sym("sh"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_pack_be",
      sexp(
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op"))),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("mlen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("s"),
                  sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("k"), int64_t{3}), int64_t{3})
                )
              ),
              sexp(
                al_sym("bv"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    al_sym("w"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("k"), int64_t{7}), int64_t{3})
                  ),
                  int64_t{255}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("o"),
              sexp(al_sym("-"), sexp(al_sym("-"), al_sym("mlen"), int64_t{1}), al_sym("k")),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv"))
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_ct_gather",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("tblp"), al_sym("i64")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{2}), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_mont_gather_hw",
          al_sym("dp"),
          al_sym("tblp"),
          al_sym("idx"),
          al_sym("nl")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
            sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("j"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), int64_t{16}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("diff"), al_sym("i64"), sexp(al_sym("xor"), al_sym("k"), al_sym("idx"))),
                sexp(
                  al_sym("nz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("or"), al_sym("diff"), sexp(al_sym("-"), int64_t{0}, al_sym("diff"))),
                    int64_t{63}
                  )
                ),
                sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("nz"), int64_t{1})),
                sexp(
                  al_sym("ep"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tblp"), sexp(al_sym("*"), al_sym("k"), al_sym("nb")))
                  )
                ),
                sexp(al_sym("o"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("o"), al_sym("nb")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("d"),
                  al_sym("o"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("o")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), al_sym("o")),
                      al_sym("mask")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("o"), sexp(al_sym("+"), al_sym("o"), int64_t{8}))
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        )
      )
    )
  );
}

/// Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_prep_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_setup_r2",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("omp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{1024})),
          sexp(al_sym("r2p"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{512})),
          sexp(al_sym("winp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2560})),
          sexp(al_sym("tmpp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2048})),
          sexp(
            al_sym("om"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{1024}))
          ),
          sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_mont_rmodn_hw",
            al_sym("omp"),
            al_sym("sb"),
            al_sym("tmpp"),
            al_sym("nl")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("bits"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{6})),
              sexp(al_sym("b"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("om"), al_sym("j"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("om"), int64_t{0}, int64_t{1}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("b"), al_sym("bits")),
              sexp(
                al_sym("call-void"),
                "rt_w1d_modexp_dbl_mod",
                al_sym("omp"),
                al_sym("sb"),
                al_sym("tmpp"),
                al_sym("nl")
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("winp")),
          al_sym("om"),
          al_sym("nb")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_dbl_mod",
          al_sym("winp"),
          al_sym("sb"),
          al_sym("tmpp"),
          al_sym("nl")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_mont_sqr_n",
          al_sym("winp"),
          al_sym("sb"),
          al_sym("nl"),
          int64_t{6},
          al_sym("hw")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("r2p")),
          al_sym("om"),
          al_sym("nb")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("e"), al_sym("i64"), al_sym("nl"))),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("e"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("e"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_modexp_mont_mul",
                al_sym("r2p"),
                al_sym("r2p"),
                al_sym("winp"),
                al_sym("sb"),
                al_sym("nl"),
                al_sym("hw")
              )
            ),
            sexp(al_sym("set!"), al_sym("e"), sexp(al_sym("shr"), al_sym("e"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("e"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_modexp_mont_sqr_n",
                al_sym("winp"),
                al_sym("sb"),
                al_sym("nl"),
                int64_t{1},
                al_sym("hw")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_reduce_base",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("blen"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("accp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{1536})),
          sexp(al_sym("r2p"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{512})),
          sexp(al_sym("tmpp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2048})),
          sexp(al_sym("winp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2560})),
          sexp(
            al_sym("ap"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{1536}))
          ),
          sexp(al_sym("cbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("cbytes")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), al_sym("j"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("blen"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("first"), al_sym("i64"), al_sym("blen"))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("first"), al_sym("cbytes")),
              sexp(
                al_sym("set!"),
                al_sym("first"),
                sexp(al_sym("-"), al_sym("first"), al_sym("cbytes"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_unpack_be",
              al_sym("winp"),
              al_sym("bp"),
              al_sym("first"),
              al_sym("nl")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_mont_mul",
              al_sym("accp"),
              al_sym("winp"),
              al_sym("r2p"),
              al_sym("sb"),
              al_sym("nl"),
              al_sym("hw")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pos"), al_sym("i64"), al_sym("first"))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("blen")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_mont_mul",
                  al_sym("tmpp"),
                  al_sym("accp"),
                  al_sym("r2p"),
                  al_sym("sb"),
                  al_sym("nl"),
                  al_sym("hw")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_unpack_be",
                  al_sym("winp"),
                  sexp(al_sym("+"), al_sym("bp"), al_sym("pos")),
                  al_sym("cbytes"),
                  al_sym("nl")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_mont_mul",
                  al_sym("accp"),
                  al_sym("winp"),
                  al_sym("r2p"),
                  al_sym("sb"),
                  al_sym("nl"),
                  al_sym("hw")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_add_mod",
                  al_sym("accp"),
                  al_sym("tmpp"),
                  al_sym("accp"),
                  al_sym("sb"),
                  al_sym("winp"),
                  al_sym("nl")
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("cbytes")))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_step4",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("nib"), al_sym("i64")),
        sexp(al_sym("nl"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("accp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{1536})),
          sexp(al_sym("winp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2560})),
          sexp(al_sym("tblp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{4128}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_mont_sqr_n",
          al_sym("accp"),
          al_sym("sb"),
          al_sym("nl"),
          int64_t{4},
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_ct_gather",
          al_sym("winp"),
          al_sym("tblp"),
          al_sym("nib"),
          al_sym("nl"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_mont_mul",
          al_sym("accp"),
          al_sym("accp"),
          al_sym("winp"),
          al_sym("sb"),
          al_sym("nl"),
          al_sym("hw")
        )
      )
    )
  );
}

/// Exponentiation driver and `bytes-modexp-ct` builtin entrypoint.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_entry_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_raw",
      sexp(
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("om"), al_sym("i64")),
        sexp(al_sym("oo"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("blen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8})
          ),
          sexp(
            al_sym("elen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oe")), int64_t{8})
          ),
          sexp(
            al_sym("mlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om")), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("mlen"), int64_t{7}), int64_t{3})
          ),
          sexp(al_sym("stride"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{3})),
          sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_modexp_hw_flags")),
          sexp(al_sym("scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{12800})),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scr"))),
          sexp(al_sym("omp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{1024})),
          sexp(al_sym("accp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{1536})),
          sexp(al_sym("tmpp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2048})),
          sexp(al_sym("winp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{2560})),
          sexp(al_sym("tblp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{4128}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_unpack_be",
          al_sym("sb"),
          sexp(al_sym("+"), al_sym("om"), int64_t{16}),
          al_sym("mlen"),
          al_sym("nl")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("w0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
            ),
            sexp(al_sym("inv"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inv"),
            sexp(
              al_sym("*"),
              al_sym("inv"),
              sexp(al_sym("-"), int64_t{2}, sexp(al_sym("*"), al_sym("w0"), al_sym("inv")))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{3072})),
            int64_t{1040},
            sexp(al_sym("-"), int64_t{0}, al_sym("inv"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_setup_r2",
          al_sym("sb"),
          al_sym("nl"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_reduce_base",
          al_sym("sb"),
          sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
          al_sym("blen"),
          al_sym("nl"),
          al_sym("hw")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("tblp")),
          sexp(al_sym("i64->ptr"), al_sym("omp")),
          al_sym("stride")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tblp"), al_sym("stride"))),
          sexp(al_sym("i64->ptr"), al_sym("accp")),
          al_sym("stride")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{2})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), int64_t{16}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_mont_mul",
              sexp(al_sym("+"), al_sym("tblp"), sexp(al_sym("*"), al_sym("k"), al_sym("stride"))),
              sexp(
                al_sym("+"),
                al_sym("tblp"),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("k"), int64_t{1}), al_sym("stride"))
              ),
              sexp(al_sym("+"), al_sym("tblp"), al_sym("stride")),
              al_sym("sb"),
              al_sym("nl"),
              al_sym("hw")
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("elen"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("accp")),
            sexp(al_sym("i64->ptr"), al_sym("omp")),
            al_sym("stride")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("es"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oe"), int64_t{16}))
              ),
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("es"), int64_t{0})
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_ct_gather",
              al_sym("accp"),
              al_sym("tblp"),
              sexp(al_sym("shr"), al_sym("b0"), int64_t{4}),
              al_sym("nl"),
              al_sym("hw")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_step4",
              al_sym("sb"),
              sexp(al_sym("and"), al_sym("b0"), int64_t{15}),
              al_sym("nl"),
              al_sym("hw")
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("elen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("es"), al_sym("i"))
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_step4",
                  al_sym("sb"),
                  sexp(al_sym("shr"), al_sym("eb"), int64_t{4}),
                  al_sym("nl"),
                  al_sym("hw")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_modexp_step4",
                  al_sym("sb"),
                  sexp(al_sym("and"), al_sym("eb"), int64_t{15}),
                  al_sym("nl"),
                  al_sym("hw")
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("stride")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("winp")),
              al_sym("j"),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("winp")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_mont_mul",
          al_sym("tmpp"),
          al_sym("accp"),
          al_sym("winp"),
          al_sym("sb"),
          al_sym("nl"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_modexp_pack_be",
          sexp(al_sym("+"), al_sym("oo"), int64_t{16}),
          al_sym("tmpp"),
          al_sym("mlen")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_aead_zero_buf",
          al_sym("scr"),
          sexp(al_sym("+"), int64_t{4128}, sexp(al_sym("shl"), al_sym("stride"), int64_t{4}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_modexp_scrub_stack",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{14336}))),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("buf"), int64_t{14336})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_modexp_ct",
      sexp(
        sexp(al_sym("base"), al_sym("val")),
        sexp(al_sym("exp"), al_sym("val")),
        sexp(al_sym("mod"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("base"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("exp"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mod")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2})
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
            sexp(
              al_sym("blen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("elen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("we"), int64_t{2})),
                int64_t{8}
              )
            ),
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
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("mlen"), int64_t{1}), int64_t{511}),
              sexp(al_sym("u>"), al_sym("blen"), int64_t{512}),
              sexp(al_sym("u>"), al_sym("elen"), int64_t{512})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_modexp_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mp0"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wm"), int64_t{2}), int64_t{16})
                )
              ),
              sexp(
                al_sym("last"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("mp0"),
                    sexp(al_sym("-"), al_sym("mlen"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("hi_or"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), sexp(al_sym("-"), al_sym("mlen"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("hi_or"),
                sexp(
                  al_sym("or"),
                  al_sym("hi_or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("mp0"), al_sym("i"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bad"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("xor"), sexp(al_sym("and"), al_sym("last"), int64_t{1}), int64_t{1}),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("=="), al_sym("hi_or"), int64_t{0}),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("<"), al_sym("last"), int64_t{3}),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("bad"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_modexp_bad")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nl"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("mlen"), int64_t{7}), int64_t{3})
                ),
                sexp(al_sym("nl2"), al_sym("i64"), sexp(al_sym("*"), al_sym("nl"), al_sym("nl")))
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shl"), al_sym("nl2"), int64_t{2})),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("*"),
                      al_sym("nl2"),
                      sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("elen"), int64_t{3}), int64_t{48})
                    ),
                    int64_t{2}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("mlen"))),
              sexp(
                al_sym("ob"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("base")), int64_t{2})
              ),
              sexp(
                al_sym("oe"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("exp")), int64_t{2})
              ),
              sexp(
                al_sym("om"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("mod")), int64_t{2})
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_modexp_raw",
              al_sym("ob"),
              al_sym("oe"),
              al_sym("om"),
              al_sym("oo")
            ),
            sexp(al_sym("call-void"), "rt_w1d_modexp_scrub_stack"),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_p384_sw_lo() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_pw",
      sexp(sexp(al_sym("i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("select"),
          sexp(al_sym("=="), al_sym("i"), int64_t{0}),
          int64_t{4294967295LL},
          sexp(
            al_sym("select"),
            sexp(al_sym("=="), al_sym("i"), int64_t{1}),
            int64_t{-4294967296LL},
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("i"), int64_t{2}),
              int64_t{-2},
              int64_t{-1}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_csub",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("top"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{6}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{3})),
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("s"), al_sym("o"))
              ),
              sexp(
                al_sym("pj"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_ecc_p384_pw", al_sym("i"))
              ),
              sexp(al_sym("y"), al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("pj")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("u"),
              al_sym("o"),
              sexp(al_sym("-"), al_sym("y"), al_sym("w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("x"), al_sym("pj")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("y"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("keep"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("top"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{48}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("s"), al_sym("j"))
                ),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), al_sym("j"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                al_sym("j"),
                sexp(
                  al_sym("xor"),
                  al_sym("y"),
                  sexp(al_sym("and"), al_sym("keep"), sexp(al_sym("xor"), al_sym("x"), al_sym("y")))
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("j"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_add_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{48}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("i"))
              ),
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("x"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
                )
              ),
              sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("i"), al_sym("s2")),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_csub",
          al_sym("dp"),
          sexp(al_sym("ptr->i64"), al_sym("u")),
          al_sym("c")
        ),
        sexp(al_sym("memset"), al_sym("u"), int64_t{0}, int64_t{48})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_sub_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{48}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("i"))
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
              ),
              sexp(al_sym("z"), al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("y")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("u"),
              al_sym("i"),
              sexp(al_sym("-"), al_sym("z"), al_sym("w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("x"), al_sym("y")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("z"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("w"))),
            sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{6}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{3})),
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), al_sym("o"))
                ),
                sexp(
                  al_sym("s"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("x"),
                    sexp(
                      al_sym("and"),
                      al_sym("m"),
                      sexp(al_sym("call"), "rt_w1d_ecc_p384_pw", al_sym("j"))
                    )
                  )
                ),
                sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("o"), al_sym("s2")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("o"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        )
      )
    )
  );
}

/// Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_p384_sw_hi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_mul_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(true, al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("memset"), true, int64_t{0}, int64_t{64}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{48}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bi"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{48}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("aj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("j"))
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("aj"), al_sym("bi"))),
                  sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("umulh"), al_sym("aj"), al_sym("bi"))),
                  sexp(
                    al_sym("tj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, al_sym("j"))
                  ),
                  sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("tj"), al_sym("lo"))),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s1"), al_sym("c")))
                ),
                sexp(al_sym("store"), al_sym("i64"), true, al_sym("j"), al_sym("s2")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("+"),
                    al_sym("hi"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s1"), al_sym("tj")),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s2"), al_sym("s1")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("t6"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, int64_t{48})
                ),
                sexp(al_sym("s6"), al_sym("i64"), sexp(al_sym("+"), al_sym("t6"), al_sym("c")))
              ),
              sexp(al_sym("store"), al_sym("i64"), true, int64_t{48}, al_sym("s6")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                int64_t{56},
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s6"), al_sym("t6")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{0})),
              sexp(al_sym("lv"), al_sym("i64"), sexp(al_sym("shl"), al_sym("t0"), int64_t{32})),
              sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), al_sym("lv"))),
              sexp(
                al_sym("cf"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("m"), al_sym("t0")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("hv"), al_sym("i64"), sexp(al_sym("shr"), al_sym("m"), int64_t{32})),
              sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("+"), al_sym("hv"), al_sym("cf"))),
              sexp(al_sym("v1"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{8})),
              sexp(al_sym("r1"), al_sym("i64"), sexp(al_sym("+"), al_sym("v1"), al_sym("c0"))),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("r1"), al_sym("v1")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{16})
            ),
            sexp(al_sym("store"), al_sym("i64"), true, int64_t{8}, al_sym("r1")),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), int64_t{48}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("vk"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, al_sym("k"))
                  ),
                  sexp(al_sym("rk"), al_sym("i64"), sexp(al_sym("+"), al_sym("vk"), al_sym("c")))
                ),
                sexp(al_sym("store"), al_sym("i64"), true, al_sym("k"), al_sym("rk")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("rk"), al_sym("vk")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v6"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, int64_t{48})
                ),
                sexp(al_sym("r6a"), al_sym("i64"), sexp(al_sym("+"), al_sym("v6"), al_sym("m"))),
                sexp(
                  al_sym("c6a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("r6a"), al_sym("v6")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("r6b"), al_sym("i64"), sexp(al_sym("+"), al_sym("r6a"), al_sym("c"))),
                sexp(
                  al_sym("c6b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("r6b"), al_sym("r6a")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), true, int64_t{48}, al_sym("r6b")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                int64_t{56},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), true, int64_t{56}),
                  sexp(al_sym("+"), al_sym("c6a"), al_sym("c6b"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("mh"), al_sym("i64"), sexp(al_sym("+"), al_sym("m"), al_sym("hv"))),
                sexp(
                  al_sym("mh_hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("mh"), al_sym("m")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("u1"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{8})),
                sexp(
                  al_sym("bor"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("u1"), al_sym("lv")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("u2"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), true, int64_t{16})
                ),
                sexp(al_sym("d2a"), al_sym("i64"), sexp(al_sym("-"), al_sym("u2"), al_sym("mh"))),
                sexp(
                  al_sym("b2a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("u2"), al_sym("mh")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("d2b"), al_sym("i64"), sexp(al_sym("-"), al_sym("d2a"), al_sym("bor"))),
                sexp(
                  al_sym("b2b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("d2a"), al_sym("bor")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("q"), al_sym("i64"), int64_t{24})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                int64_t{0},
                sexp(al_sym("-"), al_sym("u1"), al_sym("lv"))
              ),
              sexp(al_sym("store"), al_sym("i64"), true, int64_t{8}, al_sym("d2b")),
              sexp(
                al_sym("set!"),
                al_sym("bor"),
                sexp(al_sym("+"), al_sym("mh_hi"), sexp(al_sym("+"), al_sym("b2a"), al_sym("b2b")))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("q"), int64_t{56}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("uq"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), true, al_sym("q"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    true,
                    sexp(al_sym("-"), al_sym("q"), int64_t{8}),
                    sexp(al_sym("-"), al_sym("uq"), al_sym("bor"))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("bor"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("uq"), al_sym("bor")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                true,
                int64_t{48},
                sexp(al_sym("-"), sexp(al_sym("load"), al_sym("i64"), true, int64_t{56}), al_sym("bor"))
              ),
              sexp(al_sym("store"), al_sym("i64"), true, int64_t{56}, int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_csub",
          al_sym("dp"),
          al_sym("tp"),
          sexp(al_sym("load"), al_sym("i64"), true, int64_t{48})
        ),
        sexp(al_sym("memset"), true, int64_t{0}, int64_t{64})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_sqr_sw",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("src"), al_sym("i64"), al_sym("ap")),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_mul_sw",
            al_sym("dp"),
            al_sym("src"),
            al_sym("src"),
            al_sym("tp")
          ),
          sexp(al_sym("set!"), al_sym("src"), al_sym("dp")),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_mul",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_p384_mont_mul_hw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul_sw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp"),
          al_sym("tp")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_sqr",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_p384_mont_sq_hw", al_sym("dp"), al_sym("ap"), al_sym("n")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr_sw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("n"),
          al_sym("tp")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_add",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_p384_add_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_add_sw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_sub",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_p384_sub_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub_sw",
          al_sym("dp"),
          al_sym("ap"),
          al_sym("bp")
        )
      )
    )
  );
}

/// P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_p384_codec() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_pack",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("ap"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("m"), al_sym("i64"), int64_t{281474976710655LL}),
          sexp(
            al_sym("l0"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l1"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{8}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l2"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{16}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l3"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{24}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l4"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{32}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l5"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{40}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l6"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{48}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("l7"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{56}),
              al_sym("m")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{0},
          sexp(al_sym("or"), al_sym("l0"), sexp(al_sym("shl"), al_sym("l1"), int64_t{48}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{8},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("l1"), int64_t{16}),
            sexp(al_sym("shl"), al_sym("l2"), int64_t{32})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{16},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("l2"), int64_t{32}),
            sexp(al_sym("shl"), al_sym("l3"), int64_t{16})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{24},
          sexp(al_sym("or"), al_sym("l4"), sexp(al_sym("shl"), al_sym("l5"), int64_t{48}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{32},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("l5"), int64_t{16}),
            sexp(al_sym("shl"), al_sym("l6"), int64_t{32})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{40},
          sexp(
            al_sym("or"),
            sexp(al_sym("shr"), al_sym("l6"), int64_t{32}),
            sexp(al_sym("shl"), al_sym("l7"), int64_t{16})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_unpack",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("ap"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("m"), al_sym("i64"), int64_t{281474976710655LL}),
          sexp(
            al_sym("w0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0})
          ),
          sexp(
            al_sym("w1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{8})
          ),
          sexp(
            al_sym("w2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{16})
          ),
          sexp(
            al_sym("w3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{24})
          ),
          sexp(
            al_sym("w4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{32})
          ),
          sexp(
            al_sym("w5"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{40})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{0},
          sexp(al_sym("and"), al_sym("w0"), al_sym("m"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{8},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("w0"), int64_t{48}),
              sexp(al_sym("shl"), al_sym("w1"), int64_t{16})
            ),
            al_sym("m")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{16},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("w1"), int64_t{32}),
              sexp(al_sym("shl"), al_sym("w2"), int64_t{32})
            ),
            al_sym("m")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{24},
          sexp(al_sym("shr"), al_sym("w2"), int64_t{16})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{32},
          sexp(al_sym("and"), al_sym("w3"), al_sym("m"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{40},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("w3"), int64_t{48}),
              sexp(al_sym("shl"), al_sym("w4"), int64_t{16})
            ),
            al_sym("m")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{48},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("w4"), int64_t{32}),
              sexp(al_sym("shl"), al_sym("w5"), int64_t{32})
            ),
            al_sym("m")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("d"),
          int64_t{56},
          sexp(al_sym("shr"), al_sym("w5"), int64_t{16})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_zero_mask",
      sexp(sexp(al_sym("ap"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(
            al_sym("v"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{8})
              ),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{24})
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{32}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{40})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("or"), al_sym("v"), sexp(al_sym("-"), int64_t{0}, al_sym("v"))),
              int64_t{63}
            ),
            int64_t{1}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_booth",
      sexp(sexp(al_sym("kp"), al_sym("i64")), sexp(al_sym("win"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("k"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("win"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{0}),
                int64_t{1}
              ),
              int64_t{63}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("win"), int64_t{76}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("k"), int64_t{40}),
                int64_t{59}
              ),
              int64_t{31}
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pos"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("*"), int64_t{5}, al_sym("win")), int64_t{1})
            ),
            sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("pos"), int64_t{6})),
            sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("and"), al_sym("pos"), int64_t{63})),
            sexp(
              al_sym("lo"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("k"),
                  sexp(al_sym("shl"), al_sym("wi"), int64_t{3})
                ),
                al_sym("sh")
              )
            ),
            sexp(
              al_sym("hi"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("sh"), int64_t{58}),
                  sexp(al_sym("<"), al_sym("wi"), int64_t{5})
                ),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("k"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("wi"), int64_t{1}), int64_t{3})
                  ),
                  sexp(al_sym("-"), int64_t{64}, al_sym("sh"))
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("lo"), al_sym("hi")), int64_t{63})
          )
        )
      )
    )
  );
}

/// P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_p384_pt_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_dbl",
      sexp(
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{336})),
          sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{48})),
          sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{96})),
          sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{144})),
          sexp(al_sym("t4"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{192})),
          sexp(al_sym("t5"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{240})),
          sexp(al_sym("t6"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{288})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{48})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{96})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sqr",
            al_sym("t0"),
            al_sym("pz"),
            int64_t{1},
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sqr",
            al_sym("t1"),
            al_sym("py"),
            int64_t{1},
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_mul",
            al_sym("t2"),
            al_sym("px"),
            al_sym("t1"),
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("t4"),
            al_sym("px"),
            al_sym("t0"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t5"),
            al_sym("px"),
            al_sym("t0"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_mul",
            al_sym("t3"),
            al_sym("t4"),
            al_sym("t5"),
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t4"),
            al_sym("t3"),
            al_sym("t3"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t3"),
            al_sym("t4"),
            al_sym("t3"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t4"),
            al_sym("py"),
            al_sym("pz"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sqr",
            al_sym("t4"),
            al_sym("t4"),
            int64_t{1},
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("t4"),
            al_sym("t4"),
            al_sym("t1"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("pz"),
            al_sym("t4"),
            al_sym("t0"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t4"),
            al_sym("t2"),
            al_sym("t2"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t4"),
            al_sym("t4"),
            al_sym("t4"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t5"),
            al_sym("t4"),
            al_sym("t4"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sqr",
            al_sym("t6"),
            al_sym("t3"),
            int64_t{1},
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("px"),
            al_sym("t6"),
            al_sym("t5"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("t4"),
            al_sym("t4"),
            al_sym("px"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_mul",
            al_sym("t4"),
            al_sym("t3"),
            al_sym("t4"),
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sqr",
            al_sym("t6"),
            al_sym("t1"),
            int64_t{1},
            al_sym("hw"),
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            al_sym("hw")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_p384_sub",
            al_sym("py"),
            al_sym("t4"),
            al_sym("t6"),
            al_sym("hw")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{336})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_jadd",
      sexp(
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("dbl_fb"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{912})),
          sexp(al_sym("z1z1"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("z2z2"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{48})),
          sexp(al_sym("u1"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{96})),
          sexp(al_sym("u2"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{144})),
          sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{192})),
          sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{240})),
          sexp(al_sym("hh"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{288})),
          sexp(al_sym("ii"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{336})),
          sexp(al_sym("jj"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{384})),
          sexp(al_sym("rr"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{432})),
          sexp(al_sym("vv"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{480})),
          sexp(al_sym("qy"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{528})),
          sexp(al_sym("rx"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{576})),
          sexp(al_sym("ry"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{624})),
          sexp(al_sym("rz"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{672})),
          sexp(al_sym("z0"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{720})),
          sexp(al_sym("dt"), al_sym("i64"), sexp(al_sym("+"), al_sym("z1z1"), int64_t{768})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{48})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{96})),
          sexp(al_sym("qx"), al_sym("i64"), al_sym("qp")),
          sexp(al_sym("qy0"), al_sym("i64"), sexp(al_sym("+"), al_sym("qp"), int64_t{48})),
          sexp(al_sym("qz"), al_sym("i64"), sexp(al_sym("+"), al_sym("qp"), int64_t{96})),
          sexp(
            al_sym("nm"),
            al_sym("i64"),
            sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("neg"), int64_t{1}))
          ),
          sexp(
            al_sym("z1z"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_ecc_p384_zero_mask", al_sym("pz"))
          ),
          sexp(
            al_sym("z2z"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_ecc_p384_zero_mask", al_sym("qz"))
          )
        ),
        sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("z0")), int64_t{0}, int64_t{48}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("u1"),
          al_sym("z0"),
          al_sym("qy0"),
          al_sym("hw")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("qy")),
          sexp(al_sym("i64->ptr"), al_sym("qy0")),
          int64_t{48}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("qy"),
          al_sym("u1"),
          int64_t{6},
          al_sym("nm")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr",
          al_sym("z1z1"),
          al_sym("pz"),
          int64_t{1},
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr",
          al_sym("z2z2"),
          al_sym("qz"),
          int64_t{1},
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("u1"),
          al_sym("px"),
          al_sym("z2z2"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("u2"),
          al_sym("qx"),
          al_sym("z1z1"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("s1"),
          al_sym("qz"),
          al_sym("z2z2"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("s1"),
          al_sym("py"),
          al_sym("s1"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("s2"),
          al_sym("pz"),
          al_sym("z1z1"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("s2"),
          al_sym("qy"),
          al_sym("s2"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("hh"),
          al_sym("u2"),
          al_sym("u1"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rr"),
          al_sym("s2"),
          al_sym("s1"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_add",
          al_sym("rr"),
          al_sym("rr"),
          al_sym("rr"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_add",
          al_sym("ii"),
          al_sym("hh"),
          al_sym("hh"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr",
          al_sym("ii"),
          al_sym("ii"),
          int64_t{1},
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("jj"),
          al_sym("hh"),
          al_sym("ii"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("vv"),
          al_sym("u1"),
          al_sym("ii"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr",
          al_sym("rx"),
          al_sym("rr"),
          int64_t{1},
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rx"),
          al_sym("rx"),
          al_sym("jj"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rx"),
          al_sym("rx"),
          al_sym("vv"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rx"),
          al_sym("rx"),
          al_sym("vv"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("ry"),
          al_sym("vv"),
          al_sym("rx"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("ry"),
          al_sym("rr"),
          al_sym("ry"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("u1"),
          al_sym("s1"),
          al_sym("jj"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_add",
          al_sym("u1"),
          al_sym("u1"),
          al_sym("u1"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("ry"),
          al_sym("ry"),
          al_sym("u1"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_add",
          al_sym("rz"),
          al_sym("pz"),
          al_sym("qz"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sqr",
          al_sym("rz"),
          al_sym("rz"),
          int64_t{1},
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rz"),
          al_sym("rz"),
          al_sym("z1z1"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_sub",
          al_sym("rz"),
          al_sym("rz"),
          al_sym("z2z2"),
          al_sym("hw")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_p384_mul",
          al_sym("rz"),
          al_sym("rz"),
          al_sym("hh"),
          al_sym("hw"),
          al_sym("tp")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("dbl_fb"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hz"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_ecc_p384_zero_mask", al_sym("hh"))
              ),
              sexp(
                al_sym("rzm"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_ecc_p384_zero_mask", al_sym("rr"))
              ),
              sexp(
                al_sym("dm"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("and"), al_sym("hz"), al_sym("rzm")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("xor"), al_sym("z1z"), int64_t{-1}),
                    sexp(al_sym("xor"), al_sym("z2z"), int64_t{-1})
                  )
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("dt")),
              sexp(al_sym("i64->ptr"), al_sym("pp")),
              int64_t{144}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_p384_dbl",
              al_sym("dt"),
              int64_t{1},
              al_sym("hw"),
              al_sym("tp")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_cmov",
              al_sym("rx"),
              al_sym("dt"),
              int64_t{18},
              al_sym("dm")
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("rx"),
          al_sym("qx"),
          int64_t{6},
          al_sym("z1z")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("ry"),
          al_sym("qy"),
          int64_t{6},
          al_sym("z1z")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("rz"),
          al_sym("qz"),
          int64_t{6},
          al_sym("z1z")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("rx"),
          al_sym("pp"),
          int64_t{18},
          al_sym("z2z")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pp")),
          sexp(al_sym("i64->ptr"), al_sym("rx")),
          int64_t{144}
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{912})
      )
    )
  );
}

/// P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_p384_mulp_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_mulp",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2656})),
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("qpt"), al_sym("i64"), sexp(al_sym("+"), al_sym("tbl"), int64_t{2304})),
          sexp(al_sym("acc"), al_sym("i64"), sexp(al_sym("+"), al_sym("tbl"), int64_t{2448})),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("tbl"), int64_t{2592})),
          sexp(al_sym("m"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("win"), al_sym("i64"), int64_t{76})
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("tbl")),
          sexp(al_sym("i64->ptr"), al_sym("bp")),
          int64_t{96}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("z1p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tbl"), int64_t{96}))
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{0}, int64_t{-4294967295LL}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{8}, int64_t{4294967295LL}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{16}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{24}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{32}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("z1p"), int64_t{40}, int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("m"), int64_t{16}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dst"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("m"), int64_t{144}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("m"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("tbl"),
                      sexp(al_sym("*"), sexp(al_sym("shr"), al_sym("m"), int64_t{1}), int64_t{144})
                    )
                  ),
                  int64_t{144}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p384_dbl",
                  al_sym("dst"),
                  int64_t{1},
                  al_sym("hw"),
                  al_sym("tp")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("tbl"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("m"), int64_t{1}), int64_t{144})
                    )
                  ),
                  int64_t{144}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p384_jadd",
                  al_sym("dst"),
                  al_sym("tbl"),
                  int64_t{0},
                  al_sym("hw"),
                  al_sym("tp"),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("+"), al_sym("m"), int64_t{1}))
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), al_sym("acc")),
          int64_t{0},
          int64_t{144}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("win"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w6"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1d_ecc_p384_booth", al_sym("kp"), al_sym("win"))
              ),
              sexp(
                al_sym("sign"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w6"), int64_t{5}), int64_t{1})
              ),
              sexp(al_sym("sm"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("sign"))),
              sexp(
                al_sym("wabs"),
                al_sym("i64"),
                sexp(al_sym("xor"), al_sym("w6"), sexp(al_sym("and"), al_sym("sm"), int64_t{63}))
              ),
              sexp(
                al_sym("mag"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("wabs"), int64_t{1}), int64_t{1})
              ),
              sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("mag"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("win"), int64_t{76}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_dbl",
                al_sym("acc"),
                int64_t{5},
                al_sym("hw"),
                al_sym("tp")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_p384_lookup_hw",
                al_sym("qpt"),
                al_sym("tbl"),
                al_sym("idx"),
                int64_t{16}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_lookup",
                al_sym("qpt"),
                al_sym("tbl"),
                int64_t{18},
                int64_t{16},
                al_sym("idx")
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_p384_jadd",
              al_sym("acc"),
              al_sym("qpt"),
              al_sym("sign"),
              al_sym("hw"),
              al_sym("tp"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("win"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("win"), sexp(al_sym("-"), al_sym("win"), int64_t{1}))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("dp")),
          sexp(al_sym("i64->ptr"), al_sym("acc")),
          int64_t{144}
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{2656})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_op",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{5}), int64_t{1})
          ),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
          ),
          sexp(
            al_sym("dp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
          ),
          sexp(
            al_sym("ap"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
          ),
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{17}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{6}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_mul",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("bp"),
                al_sym("hw"),
                al_sym("tp")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{18}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n")),
              sexp(al_sym("!="), al_sym("b"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_sqr",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("b"),
                al_sym("hw"),
                al_sym("tp")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{19}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{6}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_add",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("bp"),
                al_sym("hw")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{20}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{6}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_sub",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("bp"),
                al_sym("hw")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{21}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{8}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_ecc_p384_pack", al_sym("dp"), al_sym("ap")),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{22}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{8}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_ecc_p384_unpack", al_sym("dp"), al_sym("ap")),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{23}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("cn"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  int64_t{6},
                  sexp(
                    al_sym("+"),
                    al_sym("c0"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("cn")), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), al_sym("cn")), al_sym("n")),
                sexp(al_sym("u<"), al_sym("b"), al_sym("n"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_cmov",
                  al_sym("dp"),
                  al_sym("ap"),
                  al_sym("cn"),
                  sexp(
                    al_sym("-"),
                    int64_t{0},
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                      int64_t{1}
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{24}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{18}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{12}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_p384_mulp",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("bp"),
                al_sym("hw")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{25}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<"), al_sym("d"), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{6}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dp")),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(al_sym("call"), "rt_w1d_ecc_p384_zero_mask", al_sym("ap")),
                  int64_t{1}
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p384_fuel",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("c"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{17}),
        sexp(al_sym("ret"), int64_t{8})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{18}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("*"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191}),
            int64_t{10}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("u>="), al_sym("op"), int64_t{19}),
          sexp(al_sym("u<="), al_sym("op"), int64_t{22})
        ),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{23}),
        sexp(al_sym("ret"), sexp(al_sym("*"), al_sym("c"), int64_t{6}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{24}),
        sexp(al_sym("ret"), int64_t{81920})
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_scrub_stack",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{7168}))),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("buf"), int64_t{7168})
      )
    )
  );
}

/// Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_dispatch() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_op",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{5}), int64_t{1})
          ),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
          ),
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("c0"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("cn"), al_sym("i64"), sexp(al_sym("shl"), al_sym("c"), int64_t{2})),
          sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{4}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cswap",
            al_sym("ap"),
            al_sym("bp"),
            al_sym("cn"),
            sexp(
              al_sym("-"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0}),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{5}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cmov",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("cn"),
            sexp(
              al_sym("-"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{10}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cmov",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("cn"),
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{6}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_pack",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("f"),
            al_sym("tp")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{7}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_unpack",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("f"),
            al_sym("tp")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{8}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("i64->ptr"), al_sym("ap")),
            sexp(al_sym("shl"), al_sym("c"), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{9}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{3})
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_ecc_lookup_hw",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("c"),
                al_sym("e"),
                al_sym("k")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_lookup",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("cn"),
                al_sym("e"),
                al_sym("k")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{11}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_fe25519_sub_hw",
                  al_sym("tp"),
                  sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                  al_sym("ap")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_p256_sub_hw",
                  al_sym("tp"),
                  sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                  al_sym("ap")
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_sub",
                al_sym("tp"),
                sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                al_sym("ap"),
                al_sym("f")
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_cmov",
              al_sym("dp"),
              al_sym("ap"),
              int64_t{4},
              int64_t{-1}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_cmov",
              al_sym("dp"),
              al_sym("tp"),
              int64_t{4},
              al_sym("m")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_slow",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("cx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cx"))),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{8})
          ),
          sexp(
            al_sym("cb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{16})
          ),
          sexp(
            al_sym("cl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{24})
          ),
          sexp(
            al_sym("hw"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{128})
          ),
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{5}), int64_t{1})
          ),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{12}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dn"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  int64_t{16},
                  int64_t{12}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("dn")), al_sym("n")),
                sexp(al_sym("!="), al_sym("b"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                  ),
                  sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_fe25519_ed_dbl_hw",
                      al_sym("dp"),
                      al_sym("b"),
                      al_sym("e")
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_ecc_ed_dbl_sw",
                      al_sym("dp"),
                      al_sym("b"),
                      al_sym("e")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("dp"), al_sym("b")),
                    sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("dp"), al_sym("b"))
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{13}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56})),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("dn"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  int64_t{16},
                  int64_t{12}
                )
              ),
              sexp(
                al_sym("an"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("e"), int64_t{2}), int64_t{0}),
                    int64_t{16},
                    int64_t{12}
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("dn")), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), al_sym("an")), al_sym("n")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>="), al_sym("b"), int64_t{8190}),
                  sexp(al_sym("u<"), al_sym("b"), al_sym("n"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(al_sym("u<"), al_sym("c0"), al_sym("n"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("ap"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("neg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("b"), int64_t{8191}),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("b"), int64_t{8190}),
                        int64_t{1},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                          ),
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_fe25519_ed_add_hw",
                      al_sym("dp"),
                      al_sym("ap"),
                      al_sym("neg"),
                      al_sym("e")
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_ecc_ed_add_sw",
                      al_sym("dp"),
                      al_sym("ap"),
                      al_sym("neg"),
                      al_sym("e")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("c0"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_p256_madd_hw",
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("neg"),
                        al_sym("rp")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_ecc_p256_madd_sw",
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("neg"),
                        al_sym("rp")
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("op"), int64_t{9}),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("c0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c1"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("c1"), int64_t{3})
                ),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("+"), al_sym("d"), sexp(al_sym("shl"), al_sym("c1"), int64_t{2})),
                  al_sym("n")
                ),
                sexp(al_sym("u<"), al_sym("b"), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("+"), al_sym("a"), sexp(al_sym("*"), al_sym("c1"), al_sym("e"))),
                    int64_t{5}
                  ),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_ecc_lookup_hw",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  al_sym("c1"),
                  al_sym("e"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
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
          sexp(al_sym("=="), al_sym("op"), int64_t{14}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{5}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f"), int64_t{1}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_inv_n",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_inv_n_pub",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{15}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("f"), int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), int64_t{256}, al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{5}), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{128}), int64_t{5}),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p256_straus",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), int64_t{310}, al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{256}), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{256}), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{96}), int64_t{5}),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_ed_straus",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{16}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("f"), int64_t{1}),
              sexp(al_sym("u<="), int64_t{220}, al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("w"), int64_t{56}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p256_vmul",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{1024}), int64_t{5}),
                  al_sym("cl")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_ecc_p256_comb",
                    al_sym("sb"),
                    sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                    al_sym("hw")
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("op"), int64_t{17}),
            sexp(al_sym("u<="), al_sym("op"), int64_t{25})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_w1d_ecc_p384_op",
              al_sym("w"),
              al_sym("sb"),
              al_sym("n"),
              al_sym("hw"),
              sexp(al_sym("+"), al_sym("cx"), int64_t{32})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("code"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{9})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_ecc_ok", al_sym("w"), al_sym("n"), al_sym("cl"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_op",
              al_sym("w"),
              sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("code"), int64_t{1}),
                sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
              ),
              sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
              sexp(al_sym("+"), al_sym("cx"), int64_t{32}),
              al_sym("sb"),
              al_sym("hw")
            )
          ),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    )
  );
}

/// Field VM main interpreter loop, output lane sanitizer, and argument validator.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_vm_run() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_run",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("cb"), al_sym("i64")),
        sexp(al_sym("cl"), al_sym("i64")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{136})),
          sexp(
            al_sym("tp"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("cx")), int64_t{32})
          ),
          sexp(al_sym("n4"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{4})),
          sexp(al_sym("pc"), al_sym("i64"), al_sym("lo")),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
          sexp(
            al_sym("hw"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_ecc_hw_flags"), int64_t{2})
          )
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tp"), int64_t{64})),
          int64_t{0},
          int64_t{32}
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{0}, al_sym("sb")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{8}, al_sym("n")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{16}, al_sym("cb")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{24}, al_sym("cl")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{128}, al_sym("hw")),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("pc"), al_sym("hi")),
            sexp(al_sym("!="), al_sym("ok"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cb")),
                  sexp(al_sym("shl"), al_sym("pc"), int64_t{3})
                )
              ),
              sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{63})),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
              ),
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("k"), int64_t{4}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("n4"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u<="), al_sym("d"), al_sym("n4")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u<="), al_sym("a"), al_sym("n4")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                        sexp(al_sym("!="), al_sym("b"), int64_t{0}),
                        sexp(al_sym("u<="), al_sym("b"), al_sym("n4"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                      ),
                      sexp(
                        al_sym("ap"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                      ),
                      sexp(
                        al_sym("bp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                      ),
                      sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("shr"), al_sym("op"), int64_t{5}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_fe25519_mul_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                          sexp(
                            al_sym("call-void"),
                            "rt_p256_mont_mul_hw",
                            al_sym("dp"),
                            al_sym("ap"),
                            al_sym("bp")
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_ecc_mul",
                          al_sym("dp"),
                          al_sym("ap"),
                          al_sym("bp"),
                          al_sym("f"),
                          al_sym("tp")
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                            sexp(al_sym("call-void"), "rt_fe25519_sq_hw", al_sym("dp"), al_sym("ap"), al_sym("b")),
                            sexp(al_sym("call-void"), "rt_p256_mont_sq_hw", al_sym("dp"), al_sym("ap"), al_sym("b"))
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_ecc_sqr",
                            al_sym("dp"),
                            al_sym("ap"),
                            al_sym("b"),
                            al_sym("f"),
                            al_sym("tp")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                              sexp(al_sym("call-void"), "rt_fe25519_add_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                              sexp(al_sym("call-void"), "rt_p256_add_hw", al_sym("dp"), al_sym("ap"), al_sym("bp"))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                              sexp(al_sym("call-void"), "rt_fe25519_sub_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                              sexp(al_sym("call-void"), "rt_p256_sub_hw", al_sym("dp"), al_sym("ap"), al_sym("bp"))
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                              sexp(
                                al_sym("call-void"),
                                "rt_w1d_ecc_add",
                                al_sym("tp"),
                                al_sym("ap"),
                                al_sym("bp"),
                                al_sym("f")
                              ),
                              sexp(
                                al_sym("call-void"),
                                "rt_w1d_ecc_sub",
                                al_sym("tp"),
                                al_sym("ap"),
                                al_sym("bp"),
                                al_sym("f")
                              )
                            ),
                            sexp(
                              al_sym("memcpy"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("i64->ptr"), al_sym("tp")),
                              int64_t{32}
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("ok"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_ecc_slow",
                  al_sym("w"),
                  sexp(al_sym("ptr->i64"), al_sym("cx"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("+"), al_sym("pc"), int64_t{1}))
          )
        ),
        sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{0}, int64_t{64}),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_san",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sb"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              al_sym("o"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("o")),
                int64_t{4503599627370495LL}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_chk",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("st"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("code"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("ws")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("wl"), int64_t{7}),
              sexp(al_sym("and"), al_sym("wh"), int64_t{7})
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
          al_sym("let*"),
          sexp(
            sexp(al_sym("u_lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3})),
            sexp(al_sym("u_hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("r_hi"), al_sym("i64"), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4095}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("u_lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("u_hi"), int64_t{0}),
              sexp(al_sym(">="), al_sym("u_hi"), int64_t{8192}),
              sexp(al_sym(">"), al_sym("u_lo"), al_sym("r_hi")),
              sexp(
                al_sym("u>"),
                al_sym("r_hi"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                    int64_t{8}
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ecc_bad")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_vm_entry() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_exec",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("code"))),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
          ),
          sexp(
            al_sym("u_lo"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lo")), int64_t{3})
          ),
          sexp(
            al_sym("u_hi"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3})
          ),
          sexp(al_sym("r_hi"), al_sym("i64"), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4095}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("u_lo"), al_sym("r_hi")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_ecc_run",
                  sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
                  al_sym("n"),
                  sexp(al_sym("+"), al_sym("wc"), int64_t{14}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                    int64_t{8}
                  ),
                  al_sym("u_lo"),
                  al_sym("r_hi")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_ecc_scrub_stack"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ecc_bad"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4096}), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_san",
            sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
            al_sym("n")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_fuel",
      sexp(
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("code")), int64_t{14})
            )
          ),
          sexp(
            al_sym("pc"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lo")), int64_t{3})
          ),
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3})
          ),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("and"), al_sym("flags"), int64_t{4095})),
          sexp(
            al_sym("cost"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{4096}), int64_t{0}),
                al_sym("n"),
                sexp(al_sym("shl"), al_sym("n"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pc"), al_sym("end")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("pc"), int64_t{3})
                )
              ),
              sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("c0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{4})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191}),
                    int64_t{2}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{12}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191}),
                    int64_t{6}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{13}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{14}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{128}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{15}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{24576}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{16}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("w"), int64_t{56}), int64_t{0}),
                    int64_t{16384},
                    int64_t{24576}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("op"), int64_t{17}),
                sexp(al_sym("u<="), al_sym("op"), int64_t{25})
              ),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(al_sym("call"), "rt_w1d_ecc_p384_fuel", al_sym("w"), al_sym("op"), al_sym("c"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{10})
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("*"),
                      al_sym("c"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                        sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("w"), int64_t{56})),
                        int64_t{1}
                      )
                    ),
                    int64_t{2}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("+"), al_sym("pc"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_sb_charge", al_sym("cost"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_ecc",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_ecc_chk",
            al_sym("st"),
            al_sym("code"),
            al_sym("lo"),
            al_sym("hi")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_fuel",
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("st"))),
            int64_t{3}
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("st"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          ),
          sexp(al_sym("pc"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{5})
              ),
              int64_t{0}
            ),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_exec",
          sexp(al_sym("+"), al_sym("pc"), int64_t{5}),
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pc"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_ecc",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3}),
              int64_t{4096}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w1d_i64v_inplace", al_sym("st")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_b_i64_vec_ecc",
          al_sym("st"),
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_ecc_chk",
            al_sym("st"),
            al_sym("code"),
            al_sym("lo"),
            al_sym("hi")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_ecc_exec",
        sexp(al_sym("val->i64"), al_sym("st")),
        al_sym("code"),
        al_sym("lo"),
        al_sym("hi")
      ),
      sexp(al_sym("ret"), al_sym("st"))
    )
  );
}

/// Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_modexp_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_modexp_mul_routines(),
    xa_append_fast(
      xa_air_rt_w1d_modexp_arith_routines(),
      xa_append_fast(
        xa_air_rt_w1d_modexp_io_routines(),
        xa_append_fast(
          xa_air_rt_w1d_modexp_prep_routines(),
          xa_append_fast(
            xa_air_rt_w1d_modexp_entry_routines(),
            xa_append_fast(
              xa_air_rt_w1d_p384_sw_lo(),
              xa_append_fast(
                xa_air_rt_w1d_p384_sw_hi(),
                xa_append_fast(
                  xa_air_rt_w1d_p384_codec(),
                  xa_append_fast(
                    xa_air_rt_w1d_p384_pt_ops(),
                    xa_append_fast(
                      xa_air_rt_w1d_p384_mulp_ops(),
                      xa_append_fast(
                        xa_air_rt_w1d_ecc_dispatch(),
                        xa_append_fast(xa_air_rt_w1d_ecc_vm_run(), xa_air_rt_w1d_ecc_vm_entry())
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
  );
}

