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

/// Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table).
[[nodiscard]] AlVal xa_air_rt_pal_win_data() {
  return nullptr;
}

/// Normalize Win32 errors and provide virtual memory wrappers.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_init_fsgsbase",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(
            al_sym("n_avx"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx2")),
                    int64_t{14}
                  ),
                  sexp(al_sym("ptr->i64"), al_sym("buf")),
                  int64_t{4}
                )
              )
            )
          ),
          sexp(
            al_sym("no_avx"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("n_avx"), int64_t{1}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
                  ),
                  int64_t{49}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("n_fma"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_fma3")),
                    int64_t{14}
                  ),
                  sexp(al_sym("ptr->i64"), al_sym("buf")),
                  int64_t{4}
                )
              )
            )
          ),
          sexp(
            al_sym("no_fma"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("n_fma"), int64_t{1}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
                  ),
                  int64_t{49}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("n_sse"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse42")),
                    int64_t{14}
                  ),
                  sexp(al_sym("ptr->i64"), al_sym("buf")),
                  int64_t{4}
                )
              )
            )
          ),
          sexp(
            al_sym("no_sse"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("n_sse"), int64_t{1}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
                  ),
                  int64_t{49}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("no_sse"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
            int64_t{0},
            int64_t{2}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("no_avx"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
              int64_t{0},
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("no_avx"), int64_t{0}),
            sexp(al_sym("=="), al_sym("no_fma"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_x64_detect_avx2_fma"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n_512"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "GetEnvironmentVariableA",
                        int64_t{0},
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx512")),
                          int64_t{14}
                        ),
                        sexp(al_sym("ptr->i64"), al_sym("buf")),
                        int64_t{4}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("not"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("n_512"), int64_t{1}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
                      ),
                      int64_t{49}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_x64_detect_avx512vl_dq")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n_s41"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "GetEnvironmentVariableA",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse41")),
                      int64_t{14}
                    ),
                    sexp(al_sym("ptr->i64"), al_sym("buf")),
                    int64_t{4}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("n_s41"), int64_t{1}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
                  ),
                  int64_t{49}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_x64_detect_sse41")
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_map_os_errno",
      sexp(sexp(al_sym("e"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{2}),
          sexp(al_sym("=="), al_sym("e"), int64_t{3})
        ),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{4}),
        sexp(al_sym("ret"), int64_t{24})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{5}),
          sexp(al_sym("=="), al_sym("e"), int64_t{32})
        ),
        sexp(al_sym("ret"), int64_t{13})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{6}),
        sexp(al_sym("ret"), int64_t{9})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{8}),
          sexp(al_sym("=="), al_sym("e"), int64_t{14})
        ),
        sexp(al_sym("ret"), int64_t{12})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{87}),
        sexp(al_sym("ret"), int64_t{22})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{80}),
          sexp(al_sym("=="), al_sym("e"), int64_t{183})
        ),
        sexp(al_sym("ret"), int64_t{17})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{109}),
          sexp(al_sym("=="), al_sym("e"), int64_t{232})
        ),
        sexp(al_sym("ret"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{112}),
        sexp(al_sym("ret"), int64_t{28})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{122}),
          sexp(al_sym("=="), al_sym("e"), int64_t{206})
        ),
        sexp(al_sym("ret"), int64_t{34})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{145}),
        sexp(al_sym("ret"), int64_t{39})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{267}),
        sexp(al_sym("ret"), int64_t{20})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("e"), int64_t{258}),
          sexp(al_sym("=="), al_sym("e"), int64_t{1460}),
          sexp(al_sym("=="), al_sym("e"), int64_t{10060})
        ),
        sexp(al_sym("ret"), int64_t{110})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10004}),
        sexp(al_sym("ret"), int64_t{4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10009}),
        sexp(al_sym("ret"), int64_t{9})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10013}),
        sexp(al_sym("ret"), int64_t{13})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10014}),
        sexp(al_sym("ret"), int64_t{14})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10022}),
        sexp(al_sym("ret"), int64_t{22})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10024}),
        sexp(al_sym("ret"), int64_t{24})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10035}),
        sexp(al_sym("ret"), int64_t{11})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10036}),
        sexp(al_sym("ret"), int64_t{115})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10037}),
        sexp(al_sym("ret"), int64_t{114})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10038}),
        sexp(al_sym("ret"), int64_t{88})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10040}),
        sexp(al_sym("ret"), int64_t{90})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10042}),
        sexp(al_sym("ret"), int64_t{92})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10047}),
        sexp(al_sym("ret"), int64_t{97})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10048}),
        sexp(al_sym("ret"), int64_t{98})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10049}),
        sexp(al_sym("ret"), int64_t{99})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10051}),
        sexp(al_sym("ret"), int64_t{101})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10053}),
        sexp(al_sym("ret"), int64_t{103})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10054}),
        sexp(al_sym("ret"), int64_t{104})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10055}),
        sexp(al_sym("ret"), int64_t{105})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10056}),
        sexp(al_sym("ret"), int64_t{106})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10057}),
        sexp(al_sym("ret"), int64_t{107})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10058}),
        sexp(al_sym("ret"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10061}),
        sexp(al_sym("ret"), int64_t{111})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("e"), int64_t{10065}),
        sexp(al_sym("ret"), int64_t{113})
      ),
      sexp(al_sym("ret"), int64_t{5})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_neg_errno",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "GetLastError", int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_neg_errno_raw",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "GetLastError", int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_anon",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("call-ext-raw"),
              "VirtualAlloc",
              int64_t{0},
              int64_t{0},
              al_sym("sz"),
              int64_t{12288},
              int64_t{4}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-12}),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_anon_raw",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("call-ext-raw"),
              "VirtualAlloc",
              int64_t{0},
              int64_t{0},
              al_sym("sz"),
              int64_t{12288},
              int64_t{4}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-12}),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_munmap",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "VirtualFree",
                  int64_t{0},
                  al_sym("addr"),
                  int64_t{0},
                  int64_t{32768}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_munmap_raw",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "VirtualFree",
                  int64_t{0},
                  al_sym("addr"),
                  int64_t{0},
                  int64_t{32768}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno_raw")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_win_prot",
      sexp(sexp(al_sym("prot"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("and"), al_sym("prot"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{2})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("p"), int64_t{2}),
            sexp(al_sym("=="), al_sym("p"), int64_t{3})
          ),
          sexp(al_sym("ret"), int64_t{4})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{4}),
          sexp(al_sym("ret"), int64_t{16})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{5}),
          sexp(al_sym("ret"), int64_t{32})
        ),
        sexp(al_sym("ret"), int64_t{64})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mprotect",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("prot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_pal_win_prot", al_sym("prot"))
          ),
          sexp(al_sym("oldp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "VirtualProtect",
                    int64_t{0},
                    al_sym("addr"),
                    al_sym("sz"),
                    al_sym("wp"),
                    sexp(al_sym("ptr->i64"), al_sym("oldp"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_file_ro",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_jit_wx",
      sexp(sexp(al_sym("write_p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    )
  );
}

/// Store native handles and sockets behind PAL descriptors.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_fd_table() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_win_fdt",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1568})
            )
          ),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cur"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nt"),
              al_sym("i64"),
              sexp(
                al_sym("call-ext-raw"),
                "VirtualAlloc",
                int64_t{0},
                int64_t{0},
                int64_t{65536},
                int64_t{12288},
                int64_t{4}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nt"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(al_sym("cas"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{0}, al_sym("nt")),
            sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), al_sym("nt"))),
            sexp(
              al_sym("call-ext-raw-void"),
              "VirtualFree",
              int64_t{0},
              al_sym("nt"),
              int64_t{0},
              int64_t{32768}
            ),
            sexp(al_sym("ret"), al_sym("old"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_fd_alloc",
      sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("kind"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ft"), al_sym("i64"), sexp(al_sym("call"), "rt_win_fdt")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ft"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-12})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{4096}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("kp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("ft"),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}), int64_t{8})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("kp"), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(al_sym("cas"), al_sym("i64"), al_sym("kp"), int64_t{0}, int64_t{0}, int64_t{-1}),
                sexp(
                  al_sym("if"),
                  al_sym("ok"),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("ft"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{0},
                      al_sym("h")
                    ),
                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("kp"), int64_t{0}, al_sym("kind")),
                    sexp(al_sym("ret"), al_sym("i"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{-24})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_fd_kind",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
          sexp(al_sym("<"), al_sym("fd"), int64_t{3})
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{3}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{4096})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ft"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1568})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ft"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("ft"),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}), int64_t{8})
                  )
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("k"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("k"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_fd_to_handle",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("fd"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call-ext-raw"), "GetStdHandle", int64_t{0}, int64_t{-10})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("fd"), int64_t{1}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call-ext-raw"), "GetStdHandle", int64_t{0}, int64_t{-11})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("fd"), int64_t{2}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call-ext-raw"), "GetStdHandle", int64_t{0}, int64_t{-12})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ft"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1568})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("ft"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}))
            ),
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_fd_release",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{3}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{4096})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ft"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1568})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ft"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("ft"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}))
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              al_sym("ft"),
              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}), int64_t{8})
            )
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Open, close, read, write, and stat Win32 files and console handles.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_fd_io() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_open",
      sexp(
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("pal_flags"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("amode"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("pal_flags"), int64_t{3})
          ),
          sexp(al_sym("access"), al_sym("i64"), int64_t{2147483648LL}),
          sexp(al_sym("disp"), al_sym("i64"), int64_t{3}),
          sexp(al_sym("kind"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("amode"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("access"), int64_t{1073741824})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("amode"), int64_t{2}),
          sexp(al_sym("set!"), al_sym("access"), int64_t{3221225472LL})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("creat"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("pal_flags"), int64_t{4})
            ),
            sexp(
              al_sym("trunc_f"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("pal_flags"), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{16}), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("trunc_f"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("access"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("amode"), int64_t{2}),
                    int64_t{2147483648LL},
                    int64_t{0}
                  ),
                  int64_t{1048580}
                )
              ),
              sexp(al_sym("set!"), al_sym("kind"), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("creat"), int64_t{0}),
              sexp(al_sym("!="), al_sym("trunc_f"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("disp"), int64_t{2}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("creat"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("disp"), int64_t{4}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("trunc_f"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("disp"), int64_t{5})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(
                al_sym("call-ext-raw"),
                "CreateFileA",
                int64_t{0},
                al_sym("path"),
                al_sym("access"),
                int64_t{7},
                int64_t{0},
                al_sym("disp"),
                int64_t{128},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("h"), int64_t{-1}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_win_fd_alloc", al_sym("h"), al_sym("kind"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
              sexp(al_sym("call-ext-raw-void"), "CloseHandle", int64_t{0}, al_sym("h"))
            ),
            sexp(al_sym("ret"), al_sym("fd"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_close",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
          sexp(al_sym("<"), al_sym("fd"), int64_t{3})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "CloseHandle", int64_t{0}, al_sym("h"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{3}),
          sexp(al_sym(">="), al_sym("fd"), int64_t{4096})
        ),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ft"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1568})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ft"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-9})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("kp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("ft"),
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("kp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("k"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-9})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok_cas"), al_sym("b1"))),
            sexp(al_sym("cas"), al_sym("i64"), al_sym("kp"), int64_t{0}, al_sym("k"), int64_t{-1}),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), al_sym("ok_cas")),
              sexp(al_sym("ret"), int64_t{-9})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("ft"), sexp(al_sym("shl"), al_sym("fd"), int64_t{4}))
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("res"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("k"), int64_t{2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "closesocket", int64_t{0}, al_sym("h"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ok"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "CloseHandle", int64_t{0}, al_sym("h"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("call"), "rt_pal_neg_errno"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_win_fd_release", al_sym("fd")),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_read",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("k"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-9})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("k"), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_pal_recvfrom",
              al_sym("fd"),
              al_sym("buf"),
              al_sym("n"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd"))
            ),
            sexp(al_sym("nr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
            sexp(al_sym("cnt"), al_sym("i64"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cnt"), int64_t{2147483647}),
            sexp(al_sym("set!"), al_sym("cnt"), int64_t{2147483647})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("nr"), int64_t{0}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "ReadFile",
                      int64_t{0},
                      al_sym("h"),
                      al_sym("buf"),
                      al_sym("cnt"),
                      sexp(al_sym("ptr->i64"), al_sym("nr")),
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "GetLastError", int64_t{0})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("e"), int64_t{109}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("nr"), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_write",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("k"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-9})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("k"), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_pal_sendto",
              al_sym("fd"),
              al_sym("buf"),
              al_sym("n"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd"))
            ),
            sexp(al_sym("nw"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
            sexp(al_sym("cnt"), al_sym("i64"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("k"), int64_t{3}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "SetFilePointerEx",
                        int64_t{0},
                        al_sym("h"),
                        int64_t{0},
                        int64_t{0},
                        int64_t{2}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cnt"), int64_t{2147483647}),
            sexp(al_sym("set!"), al_sym("cnt"), int64_t{2147483647})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("nw"), int64_t{0}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "WriteFile",
                      int64_t{0},
                      al_sym("h"),
                      al_sym("buf"),
                      al_sym("cnt"),
                      sexp(al_sym("ptr->i64"), al_sym("nw")),
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("nw"), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stat",
      sexp(
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("nofollow"), al_sym("i64")),
        sexp(al_sym("out_i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fad"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "GetFileAttributesExA",
                    int64_t{0},
                    al_sym("path"),
                    int64_t{0},
                    sexp(al_sym("ptr->i64"), al_sym("fad"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("attrs"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("fad"), int64_t{0})
                )
              ),
              sexp(
                al_sym("sz_hi"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("fad"), int64_t{28})
                )
              ),
              sexp(
                al_sym("sz_lo"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("fad"), int64_t{32})
                )
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sz_hi"), int64_t{32}), al_sym("sz_lo"))
              ),
              sexp(
                al_sym("ft_lo"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("fad"), int64_t{20})
                )
              ),
              sexp(
                al_sym("ft_hi"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("fad"), int64_t{24})
                )
              ),
              sexp(
                al_sym("ft"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("ft_hi"), int64_t{32}), al_sym("ft_lo"))
              ),
              sexp(
                al_sym("unix_100ns"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("ft"), int64_t{116444736000000000LL})
              ),
              sexp(
                al_sym("mtime_ns"),
                al_sym("i64"),
                sexp(al_sym("*"), al_sym("unix_100ns"), int64_t{100})
              ),
              sexp(
                al_sym("mode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("attrs"), int64_t{16}), int64_t{0}),
                  int64_t{16877},
                  int64_t{33188}
                )
              ),
              sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, al_sym("sz")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("mode")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{16}, al_sym("mtime_ns")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_fstat",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("out_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-9})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd"))
          ),
          sexp(al_sym("szp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("szp"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "GetFileSizeEx",
                    int64_t{0},
                    al_sym("h"),
                    sexp(al_sym("ptr->i64"), al_sym("szp"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("op"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), al_sym("szp"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{33188}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{16}, int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Wrap Windows path operations and descriptor flags; stub unsupported calls.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_paths_and_flags() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_mkdir",
      sexp(sexp(al_sym("path"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "CreateDirectoryA", int64_t{0}, al_sym("path"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_unlink",
      sexp(sexp(al_sym("path"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "DeleteFileA", int64_t{0}, al_sym("path"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_rename",
      sexp(sexp(al_sym("src"), al_sym("i64")), sexp(al_sym("dst"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ok"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "MoveFileExA",
                  int64_t{0},
                  al_sym("src"),
                  al_sym("dst"),
                  int64_t{1}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getcwd",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("buflen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "GetCurrentDirectoryA",
                  int64_t{0},
                  al_sym("buflen"),
                  al_sym("buf")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), al_sym("buflen")),
          sexp(al_sym("ret"), int64_t{-34})
        ),
        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_self_exe",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("buflen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "GetModuleFileNameA",
                  int64_t{0},
                  int64_t{0},
                  al_sym("buf"),
                  al_sym("buflen")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), al_sym("buflen")),
          sexp(al_sym("ret"), int64_t{-34})
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_readlink",
      sexp(
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("buflen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_chmod",
      sexp(sexp(al_sym("path"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_fcntl_cloexec",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_pipe",
      sexp(sexp(al_sym("fds_ptr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_posix_spawn",
      sexp(
        sexp(al_sym("pid_out"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("file_actions"), al_sym("i64")),
        sexp(al_sym("attrp"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("envp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_fcntl_nonblock",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("on"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")), int64_t{2}),
        sexp(al_sym("ret"), int64_t{-38})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("argp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("argp"),
          int64_t{0},
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("on"), int64_t{0}), int64_t{1}, int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "ioctlsocket",
                    int64_t{0},
                    sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd")),
                    int64_t{2147772030LL},
                    sexp(al_sym("ptr->i64"), al_sym("argp"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Provide clocks, RNG, process operations, and thread stack bounds.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_process_and_threads() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_clock_ns",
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
              sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_pal_futex_table"), int64_t{1032})
            )
          ),
          sexp(
            al_sym("freq"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("freq"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("fbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
            sexp(
              al_sym("call-ext-raw-void"),
              "QueryPerformanceFrequency",
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("fbuf"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("freq"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fbuf"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("freq"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("freq"), int64_t{10000000})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("freq"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
          sexp(
            al_sym("call-ext-raw-void"),
            "QueryPerformanceCounter",
            int64_t{0},
            sexp(al_sym("ptr->i64"), al_sym("cbuf"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cnt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cbuf"), int64_t{0})
              ),
              sexp(al_sym("sec"), al_sym("i64"), sexp(al_sym("sdiv"), al_sym("cnt"), al_sym("freq"))),
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("srem"), al_sym("cnt"), al_sym("freq")))
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}),
                sexp(
                  al_sym("sdiv"),
                  sexp(al_sym("*"), al_sym("rem"), int64_t{1000000000}),
                  al_sym("freq")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_nanosleep",
      sexp(sexp(al_sym("ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-ext-raw-void"), "Sleep", int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ms"), al_sym("i64"), sexp(al_sym("sdiv"), al_sym("ns"), int64_t{1000000}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ms"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("ms"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("ms"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("chunk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("ms"), int64_t{2147483647}),
                  int64_t{2147483647},
                  al_sym("ms")
                )
              )
            ),
            sexp(al_sym("call-ext-raw-void"), "Sleep", int64_t{0}, al_sym("chunk")),
            sexp(al_sym("set!"), al_sym("ms"), sexp(al_sym("-"), al_sym("ms"), al_sym("chunk")))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getrandom",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("off"))),
              sexp(
                al_sym("chunk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rem"), int64_t{2147483647}),
                  int64_t{2147483647},
                  al_sym("rem")
                )
              ),
              sexp(
                al_sym("st"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "BCryptGenRandom",
                      int64_t{0},
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                      al_sym("chunk"),
                      int64_t{2}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("st"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-5})
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("chunk")))
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_exit",
      sexp(sexp(al_sym("code"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-ext-raw-void"), "ExitProcess", int64_t{0}, al_sym("code")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_tid",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(al_sym("call-ext-raw"), "GetCurrentThreadId", int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sched_yield",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-ext-raw-void"), "SwitchToThread", int64_t{0}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(al_sym("hi"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("call-ext-raw-void"),
          "GetCurrentThreadStackLimits",
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("lo")),
          sexp(al_sym("ptr->i64"), al_sym("hi"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lo"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("v"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("v"), int64_t{65536}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit_raw",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(al_sym("hi"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lo"), int64_t{0}, int64_t{0}),
        sexp(
          al_sym("call-ext-raw-void"),
          "GetCurrentThreadStackLimits",
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("lo")),
          sexp(al_sym("ptr->i64"), al_sym("hi"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lo"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("v"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("v"), int64_t{65536}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_spawn_thread",
      sexp(
        sexp(al_sym("entry"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("sbase"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("counted"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_handle",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(al_sym("call-ext-raw"), "GetCurrentThreadId", int64_t{0})
          )
        )
      )
    )
  );
}

/// Provide Win32 futex waits and wakes using SRW locks and condition variables.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_futex() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_futex_table_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_table_destroy",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_wait",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("expected"), al_sym("i64")),
        sexp(al_sym("timeout_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("timeout_ns"), int64_t{-1}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pal_futex_table")),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("addr"), int64_t{3}),
                sexp(al_sym("shr"), al_sym("addr"), int64_t{11})
              ),
              int64_t{63}
            )
          ),
          sexp(
            al_sym("srw"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("b"), int64_t{8}))
          ),
          sexp(
            al_sym("cv"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("tbl"), int64_t{512}),
              sexp(al_sym("*"), al_sym("b"), int64_t{8})
            )
          ),
          sexp(
            al_sym("wc"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tbl"), int64_t{2048}),
                sexp(al_sym("*"), al_sym("b"), int64_t{8})
              )
            )
          )
        ),
        sexp(al_sym("call-ext-raw-void"), "AcquireSRWLockExclusive", int64_t{0}, al_sym("srw")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("addr")),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("cur"),
              sexp(al_sym("and"), al_sym("expected"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", int64_t{0}, al_sym("srw")),
              sexp(al_sym("ret"), int64_t{-11})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("timeout_ns"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", int64_t{0}, al_sym("srw")),
            sexp(al_sym("ret"), int64_t{-110})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tms"), al_sym("i64"), int64_t{4294967295LL})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("timeout_ns"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("timeout_ns"), int64_t{4294967294000000LL}),
              sexp(al_sym("set!"), al_sym("tms"), int64_t{4294967294LL}),
              sexp(
                al_sym("set!"),
                al_sym("tms"),
                sexp(
                  al_sym("sdiv"),
                  sexp(al_sym("+"), al_sym("timeout_ns"), int64_t{999999}),
                  int64_t{1000000}
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("wc"),
            int64_t{0},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("wc"), int64_t{0}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "SleepConditionVariableSRW",
                      int64_t{0},
                      al_sym("cv"),
                      al_sym("srw"),
                      al_sym("tms"),
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "GetLastError", int64_t{0})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("wc"),
                  int64_t{0},
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("wc"), int64_t{0}),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", int64_t{0}, al_sym("srw")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("e"), int64_t{1460}),
                  sexp(al_sym("ret"), int64_t{-110})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("wc"),
              int64_t{0},
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("wc"), int64_t{0}),
                int64_t{1}
              )
            ),
            sexp(al_sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", int64_t{0}, al_sym("srw")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_wake",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("count"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("count"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pal_futex_table")),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shr"), al_sym("addr"), int64_t{3}),
                sexp(al_sym("shr"), al_sym("addr"), int64_t{11})
              ),
              int64_t{63}
            )
          ),
          sexp(
            al_sym("srw"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("b"), int64_t{8}))
          ),
          sexp(
            al_sym("cv"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("tbl"), int64_t{512}),
              sexp(al_sym("*"), al_sym("b"), int64_t{8})
            )
          ),
          sexp(
            al_sym("wc"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tbl"), int64_t{2048}),
                sexp(al_sym("*"), al_sym("b"), int64_t{8})
              )
            )
          )
        ),
        sexp(al_sym("call-ext-raw-void"), "AcquireSRWLockExclusive", int64_t{0}, al_sym("srw")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("wc"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("w"), int64_t{0}),
            sexp(al_sym("call-ext-raw-void"), "WakeAllConditionVariable", int64_t{0}, al_sym("cv"))
          ),
          sexp(al_sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", int64_t{0}, al_sym("srw")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("w"), al_sym("count")),
            sexp(al_sym("ret"), al_sym("w")),
            sexp(al_sym("ret"), al_sym("count"))
          )
        )
      )
    )
  );
}

/// Initialize Winsock and translate PAL socket handles, addresses, and flags.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_socket_helpers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_win_wsa_ensure",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pal_futex_table")),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tbl"), int64_t{1040}))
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
            al_sym("let*"),
            sexp(
              sexp(al_sym("wsa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{408})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "WSAStartup",
                      int64_t{0},
                      int64_t{514},
                      sexp(al_sym("ptr->i64"), al_sym("wsa"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{1})
            )
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_win_wsa_neg_errno",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "WSAGetLastError", int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_sock_of",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")), int64_t{2}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd")))
    ),
    sexp(
      al_sym("routine"),
      "rt_win_sa_in",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("len"), al_sym("i64")),
        sexp(al_sym("tmp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(al_sym("<"), al_sym("len"), int64_t{2}),
          sexp(al_sym(">"), al_sym("len"), int64_t{128})
        ),
        sexp(al_sym("ret"), al_sym("addr"))
      ),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("tmp")),
        sexp(al_sym("i64->ptr"), al_sym("addr")),
        al_sym("len")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("tmp")), int64_t{0})
          ),
          int64_t{10}
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("tmp")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i16"), int64_t{23})
        )
      ),
      sexp(al_sym("ret"), al_sym("tmp"))
    ),
    sexp(
      al_sym("routine"),
      "rt_win_sa_out",
      sexp(sexp(al_sym("addr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("addr"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            ),
            int64_t{23}
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("addr")),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{10})
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_win_msg_flags",
      sexp(sexp(al_sym("fl"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("and"), al_sym("fl"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{256}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("or"), al_sym("w"), int64_t{8}))
        ),
        sexp(al_sym("ret"), al_sym("w"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_sock_ready",
      sexp(sexp(al_sym("s"), al_sym("i64")), sexp(al_sym("want"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("s")),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("want"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{10},
          sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "WSAPoll",
                    int64_t{0},
                    sexp(al_sym("ptr->i64"), al_sym("p")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1}),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_sock_flags",
      sexp(sexp(al_sym("s"), al_sym("i64")), sexp(al_sym("fl"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2048}), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("argp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("argp"), int64_t{0}, int64_t{1}),
          sexp(
            al_sym("call-ext-raw-void"),
            "ioctlsocket",
            int64_t{0},
            al_sym("s"),
            int64_t{2147772030LL},
            sexp(al_sym("ptr->i64"), al_sym("argp"))
          )
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Provide Winsock connection setup and datagram I/O.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_socket_io() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_socket",
      sexp(
        sexp(al_sym("domain"), al_sym("i64")),
        sexp(al_sym("stype"), al_sym("i64")),
        sexp(al_sym("proto"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_win_wsa_ensure"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("wd"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("domain"), int64_t{10}),
              int64_t{23},
              al_sym("domain")
            )
          ),
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(
              al_sym("call-ext-raw"),
              "socket",
              int64_t{0},
              al_sym("wd"),
              sexp(al_sym("and"), al_sym("stype"), int64_t{15}),
              al_sym("proto")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
        ),
        sexp(al_sym("call-void"), "rt_win_sock_flags", al_sym("s"), al_sym("stype")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_win_fd_alloc", al_sym("s"), int64_t{2})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("call-ext-raw-void"), "closesocket", int64_t{0}, al_sym("s"))
          ),
          sexp(al_sym("ret"), al_sym("fd"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_bind",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "bind",
                    int64_t{0},
                    al_sym("s"),
                    sexp(
                      al_sym("call"),
                      "rt_win_sa_in",
                      al_sym("addr"),
                      al_sym("addrlen"),
                      sexp(al_sym("ptr->i64"), al_sym("tmp"))
                    ),
                    al_sym("addrlen")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_listen",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("backlog"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call-ext-raw"), "listen", int64_t{0}, al_sym("s"), al_sym("backlog"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_accept",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ls"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ls"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("i64"),
              sexp(
                al_sym("call-ext-raw"),
                "accept",
                int64_t{0},
                al_sym("ls"),
                al_sym("addr"),
                al_sym("addrlen_ptr")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(al_sym("call-void"), "rt_win_sa_out", al_sym("addr")),
          sexp(al_sym("call-void"), "rt_win_sock_flags", al_sym("s"), al_sym("flags")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nfd"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_win_fd_alloc", al_sym("s"), int64_t{2})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("nfd"), int64_t{0}),
              sexp(al_sym("call-ext-raw-void"), "closesocket", int64_t{0}, al_sym("s"))
            ),
            sexp(al_sym("ret"), al_sym("nfd"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_connect",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "connect",
                    int64_t{0},
                    al_sym("s"),
                    sexp(
                      al_sym("call"),
                      "rt_win_sa_in",
                      al_sym("addr"),
                      al_sym("addrlen"),
                      sexp(al_sym("ptr->i64"), al_sym("tmp"))
                    ),
                    al_sym("addrlen")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sendto",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("cnt"), al_sym("i64"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{2147483647}),
          sexp(al_sym("set!"), al_sym("cnt"), int64_t{2147483647})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{64}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_win_sock_ready", al_sym("s"), int64_t{16}),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-11})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "sendto",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("buf"),
                    al_sym("cnt"),
                    sexp(al_sym("call"), "rt_win_msg_flags", al_sym("flags")),
                    sexp(
                      al_sym("call"),
                      "rt_win_sa_in",
                      al_sym("addr"),
                      al_sym("addrlen"),
                      sexp(al_sym("ptr->i64"), al_sym("tmp"))
                    ),
                    al_sym("addrlen")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_recvfrom",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("cnt"), al_sym("i64"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{2147483647}),
          sexp(al_sym("set!"), al_sym("cnt"), int64_t{2147483647})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{64}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_win_sock_ready", al_sym("s"), int64_t{256}),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-11})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "recvfrom",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("buf"),
                    al_sym("cnt"),
                    sexp(al_sym("call"), "rt_win_msg_flags", al_sym("flags")),
                    al_sym("addr"),
                    al_sym("addrlen_ptr")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(al_sym("call-void"), "rt_win_sa_out", al_sym("addr")),
          sexp(al_sym("ret"), al_sym("rc"))
        )
      )
    )
  );
}

/// Translate socket options and provide option access and shutdown.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_socket_options() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_win_sol_opt",
      sexp(sexp(al_sym("opt"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{2}),
        sexp(al_sym("ret"), int64_t{4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{3}),
        sexp(al_sym("ret"), int64_t{4104})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{4}),
        sexp(al_sym("ret"), int64_t{4103})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{6}),
        sexp(al_sym("ret"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{4097})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{8}),
        sexp(al_sym("ret"), int64_t{4098})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{9}),
        sexp(al_sym("ret"), int64_t{8})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{13}),
        sexp(al_sym("ret"), int64_t{128})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{20}),
        sexp(al_sym("ret"), int64_t{4102})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("opt"), int64_t{21}),
        sexp(al_sym("ret"), int64_t{4101})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_setsockopt",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("level"), al_sym("i64")),
        sexp(al_sym("optname"), al_sym("i64")),
        sexp(al_sym("optval"), al_sym("i64")),
        sexp(al_sym("optlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("wl"), al_sym("i64"), al_sym("level")),
          sexp(al_sym("wo"), al_sym("i64"), al_sym("optname")),
          sexp(al_sym("vp"), al_sym("i64"), al_sym("optval")),
          sexp(al_sym("vl"), al_sym("i64"), al_sym("optlen")),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("level"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("wl"), int64_t{65535}),
            sexp(
              al_sym("set!"),
              al_sym("wo"),
              sexp(al_sym("call"), "rt_win_sol_opt", al_sym("optname"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wo"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-92})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("optname"), int64_t{20}),
                  sexp(al_sym("=="), al_sym("optname"), int64_t{21})
                ),
                sexp(al_sym(">="), al_sym("optlen"), int64_t{16})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("optval"))),
                  sexp(
                    al_sym("ms"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("*"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("tv"), int64_t{0}),
                        int64_t{1000}
                      ),
                      sexp(
                        al_sym("sdiv"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("tv"), int64_t{8}),
                        int64_t{1000}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ms"), int64_t{0}),
                    sexp(
                      al_sym(">"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("tv"), int64_t{8}),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ms"), int64_t{1})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("tmp"),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("ms"))
                ),
                sexp(al_sym("set!"), al_sym("vp"), sexp(al_sym("ptr->i64"), al_sym("tmp"))),
                sexp(al_sym("set!"), al_sym("vl"), int64_t{4})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("optname"), int64_t{13}),
                sexp(al_sym(">="), al_sym("optlen"), int64_t{8})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("optval")))),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("tmp"),
                  int64_t{0},
                  sexp(
                    al_sym("trunc"),
                    al_sym("i16"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  al_sym("tmp"),
                  int64_t{2},
                  sexp(
                    al_sym("trunc"),
                    al_sym("i16"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{4})
                  )
                ),
                sexp(al_sym("set!"), al_sym("vp"), sexp(al_sym("ptr->i64"), al_sym("tmp"))),
                sexp(al_sym("set!"), al_sym("vl"), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("level"), int64_t{41}),
            sexp(al_sym("=="), al_sym("optname"), int64_t{26})
          ),
          sexp(al_sym("set!"), al_sym("wo"), int64_t{27})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "setsockopt",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("wl"),
                    al_sym("wo"),
                    al_sym("vp"),
                    al_sym("vl")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getsockopt",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("level"), al_sym("i64")),
        sexp(al_sym("optname"), al_sym("i64")),
        sexp(al_sym("optval"), al_sym("i64")),
        sexp(al_sym("optlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd"))),
          sexp(al_sym("wl"), al_sym("i64"), al_sym("level")),
          sexp(al_sym("wo"), al_sym("i64"), al_sym("optname"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("level"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("wl"), int64_t{65535}),
            sexp(
              al_sym("set!"),
              al_sym("wo"),
              sexp(al_sym("call"), "rt_win_sol_opt", al_sym("optname"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wo"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-92})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("level"), int64_t{41}),
            sexp(al_sym("=="), al_sym("optname"), int64_t{26})
          ),
          sexp(al_sym("set!"), al_sym("wo"), int64_t{27})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getsockopt",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("wl"),
                    al_sym("wo"),
                    al_sym("optval"),
                    al_sym("optlen_ptr")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("level"), int64_t{1}),
              sexp(al_sym("=="), al_sym("optname"), int64_t{4})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("optval")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("optval")),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("ev"))
                )
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getsockname",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getsockname",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("addr"),
                    al_sym("addrlen_ptr")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(al_sym("call-void"), "rt_win_sa_out", al_sym("addr")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getpeername",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getpeername",
                    int64_t{0},
                    al_sym("s"),
                    al_sym("addr"),
                    al_sym("addrlen_ptr")
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(al_sym("call-void"), "rt_win_sa_out", al_sym("addr")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_shutdown",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("how"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_win_sock_of", al_sym("fd")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{-88})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call-ext-raw"), "shutdown", int64_t{0}, al_sym("s"), al_sym("how"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    )
  );
}

/// Translate poll event masks and poll Win32 sockets.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_poll() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_win_poll_rev",
      sexp(sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{768}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{1024}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{2}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{48}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{4}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{1}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{2}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{4}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("or"), al_sym("r"), int64_t{32}))
        ),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_poll",
      sexp(
        sexp(al_sym("fds"), al_sym("i64")),
        sexp(al_sym("nfds"), al_sym("i64")),
        sexp(al_sym("timeout_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("nfds"), int64_t{0}),
          sexp(al_sym(">"), al_sym("nfds"), int64_t{64})
        ),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{1024})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nsock"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nready"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nfds")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("lp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("fds"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("ev"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("lp"), int64_t{4})
                )
              ),
              sexp(
                al_sym("wq"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("ptr->i64"), al_sym("wp")),
                    sexp(al_sym("*"), al_sym("i"), int64_t{16})
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              al_sym("lp"),
              int64_t{6},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("wq"), int64_t{0}, int64_t{-1}),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              al_sym("wq"),
              int64_t{8},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              al_sym("wq"),
              int64_t{10},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("call"), "rt_win_fd_kind", al_sym("fd")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("wev"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ev"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("wev"), sexp(al_sym("or"), al_sym("wev"), int64_t{256}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ev"), int64_t{4}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("wev"), sexp(al_sym("or"), al_sym("wev"), int64_t{16}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("wq"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_win_fd_to_handle", al_sym("fd"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      al_sym("wq"),
                      int64_t{8},
                      sexp(al_sym("trunc"), al_sym("i16"), al_sym("wev"))
                    ),
                    sexp(al_sym("set!"), al_sym("nsock"), sexp(al_sym("+"), al_sym("nsock"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("lp"),
                        int64_t{6},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{32})
                      ),
                      sexp(al_sym("set!"), al_sym("nready"), sexp(al_sym("+"), al_sym("nready"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("rv"), al_sym("i64"), sexp(al_sym("and"), al_sym("ev"), int64_t{5}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("rv"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i16"),
                            al_sym("lp"),
                            int64_t{6},
                            sexp(al_sym("trunc"), al_sym("i16"), al_sym("rv"))
                          ),
                          sexp(al_sym("set!"), al_sym("nready"), sexp(al_sym("+"), al_sym("nready"), int64_t{1}))
                        )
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
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nsock"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nready"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("timeout_ms"), int64_t{0}),
                sexp(al_sym("call-ext-raw-void"), "Sleep", int64_t{0}, al_sym("timeout_ms")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("timeout_ms"), int64_t{0}),
                  sexp(al_sym("call-ext-raw-void"), "Sleep", int64_t{0}, int64_t{4294967295LL})
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("nready"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "WSAPoll",
                    int64_t{0},
                    sexp(al_sym("ptr->i64"), al_sym("wp")),
                    al_sym("nfds"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("nready"), int64_t{0}),
                      int64_t{0},
                      al_sym("timeout_ms")
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_win_wsa_neg_errno"))
          ),
          sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nfds")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("wq"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("ptr->i64"), al_sym("wp")),
                      sexp(al_sym("*"), al_sym("i"), int64_t{16})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("wq"), int64_t{0}),
                  int64_t{-1}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("lr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_win_poll_rev",
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i16"), al_sym("wq"), int64_t{10})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("lr"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("fds"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                        ),
                        int64_t{6},
                        sexp(al_sym("trunc"), al_sym("i16"), al_sym("lr"))
                      ),
                      sexp(al_sym("set!"), al_sym("nready"), sexp(al_sym("+"), al_sym("nready"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("nready"))
        )
      )
    )
  );
}

/// Bridge the legacy Linux syscall surface or report unsupported calls.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_compat() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sys_mmap",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("prot"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{32}), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_mmap_anon", al_sym("sz")))
      ),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_openat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("lfl"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("pf"), al_sym("i64"), sexp(al_sym("and"), al_sym("lfl"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{64}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("pf"), sexp(al_sym("or"), al_sym("pf"), int64_t{4}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{512}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("pf"), sexp(al_sym("or"), al_sym("pf"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{1024}), int64_t{0}),
          sexp(al_sym("set!"), al_sym("pf"), sexp(al_sym("or"), al_sym("pf"), int64_t{16}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_pal_open", al_sym("path"), al_sym("pf"), al_sym("mode"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_getrandom",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(al_sym("call"), "rt_pal_getrandom", al_sym("buf"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_win_ft_sum_ns",
      sexp(sexp(al_sym("kp"), al_sym("i64")), sexp(al_sym("up"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("*"),
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{0}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("up")), int64_t{0})
          ),
          int64_t{100}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_clock_gettime",
      sexp(sexp(al_sym("clk"), al_sym("i64")), sexp(al_sym("ts_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("fb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("clk"), int64_t{0}),
            sexp(al_sym("=="), al_sym("clk"), int64_t{5})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-ext-raw-void"),
              "GetSystemTimePreciseAsFileTime",
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("fb"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("ns"),
              sexp(
                al_sym("*"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("fb"), int64_t{0}),
                  int64_t{116444736000000000LL}
                ),
                int64_t{100}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("clk"), int64_t{1}),
              sexp(al_sym("=="), al_sym("clk"), int64_t{4}),
              sexp(al_sym("=="), al_sym("clk"), int64_t{6}),
              sexp(al_sym("=="), al_sym("clk"), int64_t{7})
            ),
            sexp(al_sym("set!"), al_sym("ns"), sexp(al_sym("call"), "rt_pal_clock_ns")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("clk"), int64_t{2}),
                sexp(al_sym("=="), al_sym("clk"), int64_t{3})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("clk"), int64_t{2}),
                      int64_t{-1},
                      int64_t{-2}
                    )
                  ),
                  sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("fb"))),
                  sexp(
                    al_sym("ok"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("clk"), int64_t{2}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "GetProcessTimes",
                            int64_t{0},
                            al_sym("hp"),
                            al_sym("b"),
                            sexp(al_sym("+"), al_sym("b"), int64_t{8}),
                            sexp(al_sym("+"), al_sym("b"), int64_t{16}),
                            sexp(al_sym("+"), al_sym("b"), int64_t{24})
                          )
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "GetThreadTimes",
                            int64_t{0},
                            al_sym("hp"),
                            al_sym("b"),
                            sexp(al_sym("+"), al_sym("b"), int64_t{8}),
                            sexp(al_sym("+"), al_sym("b"), int64_t{16}),
                            sexp(al_sym("+"), al_sym("b"), int64_t{24})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_neg_errno"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ns"),
                  sexp(
                    al_sym("call"),
                    "rt_win_ft_sum_ns",
                    sexp(al_sym("+"), al_sym("b"), int64_t{16}),
                    sexp(al_sym("+"), al_sym("b"), int64_t{24})
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{-22})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tsp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("tsp"),
            int64_t{0},
            sexp(al_sym("sdiv"), al_sym("ns"), int64_t{1000000000})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("tsp"),
            int64_t{8},
            sexp(al_sym("srem"), al_sym("ns"), int64_t{1000000000})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_nanosleep",
      sexp(sexp(al_sym("req"), al_sym("i64")), sexp(al_sym("rem"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("req"))),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("*"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{0}),
                int64_t{1000000000}
              ),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8})
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_nanosleep", al_sym("ns")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_futex",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("val"), al_sym("i64")),
        sexp(al_sym("ts_i"), al_sym("i64")),
        sexp(al_sym("u2"), al_sym("i64")),
        sexp(al_sym("v3"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cmd"), al_sym("i64"), sexp(al_sym("and"), al_sym("op"), int64_t{127}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cmd"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tns"), al_sym("i64"), int64_t{-1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ts_i"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i"))),
                  sexp(
                    al_sym("sec"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("nsec"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("sec"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("nsec"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("nsec"), int64_t{1000000000})
                  ),
                  sexp(al_sym("ret"), int64_t{-22})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("tns"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">"), al_sym("sec"), int64_t{9223372036LL}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("sec"), int64_t{9223372036LL}),
                        sexp(al_sym(">"), al_sym("nsec"), int64_t{854775807})
                      )
                    ),
                    int64_t{9223372036854775807LL},
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("nsec"))
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("call"), "rt_pal_futex_wait", al_sym("addr"), al_sym("val"), al_sym("tns"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cmd"), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_pal_futex_wake", al_sym("addr"), al_sym("val"))
          )
        ),
        sexp(al_sym("ret"), int64_t{-38})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fcntl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("cmd"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_accept4",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_pal_accept",
          al_sym("fd"),
          al_sym("addr"),
          al_sym("addrlen"),
          al_sym("flags")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_ppoll",
      sexp(
        sexp(al_sym("fds"), al_sym("i64")),
        sexp(al_sym("nfds"), al_sym("i64")),
        sexp(al_sym("ts_i"), al_sym("i64")),
        sexp(al_sym("sm"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ms"), al_sym("i64"), int64_t{-1})),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ts_i"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))),
            sexp(
              al_sym("set!"),
              al_sym("ms"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0}),
                  int64_t{1000}
                ),
                sexp(
                  al_sym("sdiv"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{8}),
                  int64_t{1000000}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_pal_poll", al_sym("fds"), al_sym("nfds"), al_sym("ms"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_pipe2",
      sexp(sexp(al_sym("fds"), al_sym("i64")), sexp(al_sym("flags"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_mkdirat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(al_sym("call"), "rt_pal_mkdir", al_sym("path"), al_sym("mode"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_unlinkat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_unlink", al_sym("path")))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_renameat",
      sexp(
        sexp(al_sym("d1"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("d2"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_rename", al_sym("src"), al_sym("dst")))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_readlinkat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("buflen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fchmod",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fchmodat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_wait4",
      sexp(
        sexp(al_sym("pid"), al_sym("i64")),
        sexp(al_sym("st_ptr"), al_sym("i64")),
        sexp(al_sym("opts"), al_sym("i64")),
        sexp(al_sym("ru"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_kill",
      sexp(sexp(al_sym("pid"), al_sym("i64")), sexp(al_sym("sig"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_dup3",
      sexp(
        sexp(al_sym("oldfd"), al_sym("i64")),
        sexp(al_sym("newfd"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_ioctl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("req"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_sigaction",
      sexp(
        sexp(al_sym("sig"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("oldact"), al_sym("i64")),
        sexp(al_sym("sigsetsize"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_prlimit64",
      sexp(
        sexp(al_sym("pid"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("newlim"), al_sym("i64")),
        sexp(al_sym("oldlim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_getrlimit",
      sexp(sexp(al_sym("res"), al_sym("i64")), sexp(al_sym("rlim"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_statx",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("mask"), al_sym("i64")),
        sexp(al_sym("out_buf"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fstatat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("out_buf"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    )
  );
}

/// Initialize library TLS and attach caller threads under the lifecycle lock.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_init_and_attach() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_ensure_init_locked",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("st"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("frc"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_futex_table_init"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("frc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_lib_set_init_err",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_init_fail")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("itc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_lib_alloc_tc_raw", int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("itc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_pal_futex_table_destroy"),
            sexp(
              al_sym("call-void"),
              "rt_lib_set_init_err",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_init_fail")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("irc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_lib_run_init_on_tc", al_sym("itc"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("irc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("itc"), int64_t{65536})),
                      int64_t{0}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_lib_set_init_err",
                  sexp(al_sym("+"), al_sym("itc"), int64_t{65536})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_lib_set_init_err",
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_init_fail")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("itc")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), int64_t{135168})
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_lib_free_perm_slabs"),
              sexp(al_sym("call-void"), "rt_pal_futex_table_destroy"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0},
                int64_t{-1}
              ),
              sexp(al_sym("ret"), int64_t{-1})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("itc"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tidx"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(al_sym("call-ext-raw"), "TlsAlloc", int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tidx"), int64_t{4294967295LL}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), int64_t{135168})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_pal_futex_table_destroy"),
            sexp(al_sym("call-void"), "rt_lib_free_perm_slabs"),
            sexp(
              al_sym("call-void"),
              "rt_lib_set_init_err",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_init_fail")),
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
          int64_t{0},
          al_sym("tidx")
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i8"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf")),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
        int64_t{0},
        int64_t{1}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_ensure_init_locked"))),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_attach_tc_slow",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("irc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_ensure_init_locked"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("irc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("st"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{-2}),
                sexp(
                  al_sym("call-void"),
                  "rt_lib_set_init_err",
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_shutdown_msg")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_lib_lock_release"),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("key"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tc0"),
            al_sym("i64"),
            sexp(al_sym("call-ext-raw"), "TlsGetValue", int64_t{0}, al_sym("key"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tc0"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), al_sym("tc0"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_lib_alloc_tc_raw", int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_lib_set_init_err",
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_attach_fail")),
                    int64_t{2}
                  ),
                  int64_t{16}
                )
              ),
              sexp(al_sym("call-void"), "rt_lib_lock_release"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "TlsSetValue", int64_t{0}, al_sym("key"), al_sym("tc"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
                sexp(
                  al_sym("call-void"),
                  "rt_lib_set_init_err",
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_attach_fail")),
                      int64_t{2}
                    ),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("cp"),
              int64_t{0},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_lock_release"),
          sexp(al_sym("ret"), al_sym("tc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_attach_tc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
            int64_t{0}
          ),
          int64_t{1}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("key"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(al_sym("call-ext-raw"), "TlsGetValue", int64_t{0}, al_sym("key"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("tc"))
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_lib_attach_tc_slow")
    )
  );
}

/// Detach threads, tear down library TLS, and report the last error.
// local
[[nodiscard]] AlVal xa_air_rt_pal_win_shutdown_and_error() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_thread_detach",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
            int64_t{0}
          ),
          int64_t{1}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_lib_lock_release"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("key"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(al_sym("call-ext-raw"), "TlsGetValue", int64_t{0}, al_sym("key"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70040})),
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
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call-ext-raw"), "TlsSetValue", int64_t{0}, al_sym("key"), int64_t{0})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_lib_lock_release"),
              sexp(al_sym("ret"), int64_t{-1})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
        sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count"))
            ),
            sexp(
              al_sym("c"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("c"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("cp"),
              int64_t{0},
              sexp(al_sym("-"), al_sym("c"), int64_t{1})
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_shutdown",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{-2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("st"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0},
              int64_t{-2}
            ),
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_lib_lock_release"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
          int64_t{0},
          int64_t{-2}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("key"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("call-ext-raw-void"), "TlsFree", int64_t{0}, al_sym("key"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), int64_t{135168})
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_lib_free_perm_slabs"),
        sexp(al_sym("call-void"), "rt_pal_futex_table_destroy"),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_last_error",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
              int64_t{0}
            )
          ),
          sexp(al_sym("res"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("res"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("st"), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("eb"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf"))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("eb")), int64_t{0})
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("res"), al_sym("eb"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("key"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tc"),
                  al_sym("i64"),
                  sexp(al_sym("call-ext-raw"), "TlsGetValue", int64_t{0}, al_sym("key"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("eb"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf"))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("eb")), int64_t{0})
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("res"), al_sym("eb"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70048})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("res"), sexp(al_sym("+"), al_sym("tc"), int64_t{65536}))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_lock_release"),
        sexp(al_sym("ret"), al_sym("res"))
      )
    )
  );
}

/// Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc.
[[nodiscard]] AlVal xa_air_rt_pal_win_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_win_shutdown_and_error();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_win_init_and_attach(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_win_compat(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_win_poll(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_pal_win_socket_options(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_pal_win_socket_io(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_pal_win_socket_helpers(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_pal_win_futex(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_pal_win_process_and_threads(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_pal_win_paths_and_flags(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_pal_win_fd_io(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_pal_win_fd_table(), _x_th_11);
  return xa_append_fast(xa_air_rt_pal_win_core(), _x_th_12);
}

/// Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
/// external references of a Windows relocatable object.
[[nodiscard]] AlVal xa_air_rt_pal_win_import_names() {
  return xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_win_routines(), nullptr);
}

