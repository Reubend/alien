// [Alien pure view (cpp) | 18 fns, 0 structs | 0 effectful]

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

/// Emit the Phase 3 feature probe and counters. Masks 2 and 4 are active capabilities.
[[nodiscard]] AlVal xa_acr_p3_probe_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_p3_stat",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("which"), al_sym("i64")),
        sexp(al_sym("delta"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("r"), int64_t{4352}),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{43}), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
            al_sym("delta")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_stat_retire",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_uring_p3_stats"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{14}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("r"), int64_t{4352})),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("base")),
                sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
                al_sym("n")
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_stat_read",
      sexp(sexp(al_sym("which"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_p3_ok")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{43}), int64_t{3})
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_uring_p3_stats"), al_sym("off"))
          ),
          sexp(
            al_sym("ws"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("retired"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("n"), al_sym("i64"), al_sym("retired")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ws"), int64_t{0}),
                sexp(al_sym("<"), al_sym("i"), al_sym("nw"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("r"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("n"),
                      sexp(
                        al_sym("+"),
                        al_sym("n"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("r"), int64_t{4352})),
                          al_sym("off")
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                al_sym("retired"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), al_sym("n"))
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_probe",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("android"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("acr-lib"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("zc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_parse_env_u64",
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_send_zc")),
                  int64_t{24},
                  int64_t{0},
                  int64_t{0},
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("udp"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_parse_env_u64",
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_udp_mshot")),
                  int64_t{26},
                  int64_t{0},
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("or"), al_sym("zc"), al_sym("udp")), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_acr_p3_probe_requested", al_sym("zc"), al_sym("udp"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_probe_requested",
      sexp(sexp(al_sym("zc"), al_sym("i64")), sexp(al_sym("udp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_uring_open", int64_t{1}, int64_t{12800})
          ),
          sexp(
            al_sym("probe"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{400}))
          ),
          sexp(al_sym("bits"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), al_sym("probe")),
          int64_t{0},
          int64_t{400}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">="),
            sexp(
              al_sym("call"),
              "rt_acr_sys_io_uring_register",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
              int64_t{8},
              al_sym("probe"),
              int64_t{48}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("zc"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("probe")),
                        int64_t{394}
                      )
                    ),
                    int64_t{1}
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("bits"), int64_t{4})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("udp"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("probe")),
                        int64_t{98}
                      )
                    ),
                    int64_t{1}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_uring_enable_locked", al_sym("r")),
                  int64_t{0}
                ),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_udp_probe", al_sym("r")), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("bits"), sexp(al_sym("or"), al_sym("bits"), int64_t{2}))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
        sexp(al_sym("ret"), al_sym("bits"))
      )
    )
  );
}

/// Emit the UDP provided-buffer group, separate from the TCP group's 4 KiB buffers.
[[nodiscard]] AlVal xa_acr_udp_ring_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_udp_ring_setup",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4280}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("if"), sexp(al_sym("<"), al_sym("old"), int64_t{0}), int64_t{0}, int64_t{1})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4280},
        int64_t{-1}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("br"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{4096},
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("br"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{17825792},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(al_sym("reg"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("base"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("br"), int64_t{4096}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{256}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("br"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{0},
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("*"), al_sym("i"), int64_t{69632}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("p"),
                int64_t{8},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{69632})
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                al_sym("p"),
                int64_t{12},
                sexp(al_sym("trunc"), al_sym("i16"), al_sym("i"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("br")),
            int64_t{14},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{256})
          ),
          sexp(al_sym("memset"), al_sym("reg"), int64_t{0}, int64_t{40}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("reg"), int64_t{0}, al_sym("br")),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("reg"),
            int64_t{8},
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{256})
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            al_sym("reg"),
            int64_t{12},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{2})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_io_uring_register",
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
                int64_t{22},
                sexp(al_sym("ptr->i64"), al_sym("reg")),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), int64_t{17825792}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("br"), int64_t{4096}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4288},
            al_sym("base")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4296},
            int64_t{256}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4280},
            al_sym("br")
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_recycle",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("bid"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("br"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4280}
              )
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4296}
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("ptr->i64"), al_sym("br")),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("tail"), int64_t{255}), int64_t{4})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4288}
            ),
            sexp(al_sym("*"), al_sym("bid"), int64_t{69632})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("p"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{69632})
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("bid"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4296},
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}), int64_t{65535})
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i16"),
          al_sym("br"),
          int64_t{14},
          sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_sqe",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("msg"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym(">="),
            sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
            sexp(al_sym("call"), "rt_acr_uring_batch_limit", al_sym("r"))
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_flush_locked", al_sym("r")),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
            )
          ),
          sexp(
            al_sym("seq"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0})
            )
          ),
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              al_sym("seq"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{80})
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{24}),
                sexp(al_sym("shl"), al_sym("slot"), int64_t{6})
              )
            )
          )
        ),
        sexp(al_sym("memset"), al_sym("p"), int64_t{0}, int64_t{64}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(al_sym("or"), int64_t{139274}, sexp(al_sym("shl"), al_sym("fd"), int64_t{32}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("msg")),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("p"),
          int64_t{24},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{32}, al_sym("id")),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("p"),
          int64_t{40},
          sexp(al_sym("trunc"), al_sym("i16"), int64_t{2})
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{72}),
              sexp(al_sym("shl"), al_sym("slot"), int64_t{2})
            )
          ),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("slot"))
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("seq"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_ring_dispose",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4256}
            )
          ),
          sexp(
            al_sym("br"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4280}
            )
          ),
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4272}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_udp_release_msg", al_sym("a")),
            sexp(al_sym("call-void"), "rt_acr_udp_free_fifo", al_sym("a")),
            sexp(al_sym("set!"), al_sym("a"), al_sym("next"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("idx"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("idx"), int64_t{524288})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("br"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4264}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4288}
              ),
              int64_t{17825792}
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("br"), int64_t{4096})
          )
        )
      )
    )
  );
}

/// Emit a live loopback probe so kernels with only single-shot RECVMSG retain readiness I/O.
[[nodiscard]] AlVal xa_acr_udp_probe_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_udp_probe",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("socket"), int64_t{2}, int64_t{526338}, int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_udp_probe_fd", al_sym("r"), al_sym("fd"))
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_probe_fd",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(
            al_sym("alen"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{0},
          sexp(al_sym("or"), int64_t{2}, sexp(al_sym("shl"), int64_t{16777343}, int64_t{32}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("alen")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{16})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("<"),
              sexp(al_sym("sys"), al_sym("bind"), al_sym("fd"), al_sym("sa"), int64_t{16}),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_getsockname",
                al_sym("fd"),
                al_sym("sa"),
                al_sym("alen")
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("sys"),
                al_sym("sendto"),
                al_sym("fd"),
                al_sym("sa"),
                int64_t{1},
                int64_t{16448},
                al_sym("sa"),
                int64_t{16}
              ),
              int64_t{1}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_udp_ring_setup", al_sym("r")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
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
                int64_t{4096},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            int64_t{8},
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{28})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("bits"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_udp_sqe",
                  al_sym("r"),
                  al_sym("fd"),
                  al_sym("m"),
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_uring_submit_wait",
                  al_sym("r"),
                  int64_t{1},
                  int64_t{100000000}
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("bits"),
                  sexp(al_sym("call"), "rt_acr_udp_probe_cq", al_sym("r"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bits"), int64_t{2}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("call"),
                        "rt_acr_uring_put_locked",
                        al_sym("r"),
                        int64_t{14},
                        int64_t{-1},
                        int64_t{1},
                        int64_t{2}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("i"), int64_t{3}),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bits"), int64_t{2}), int64_t{0})
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_uring_submit_wait",
                        al_sym("r"),
                        sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
                        int64_t{10000000}
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("bits"),
                        sexp(al_sym("call"), "rt_acr_udp_probe_cq", al_sym("r"), al_sym("bits"))
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("bits"), int64_t{2}), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{4096}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4264},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("bits"), int64_t{3}),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_probe_cq",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("bits0"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ch"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
            )
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("ch"), int64_t{0})
            )
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i32"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("cq"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{112})
          ),
          sexp(al_sym("bits"), al_sym("i64"), al_sym("bits0"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("h"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("cq"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("and"),
                        al_sym("h"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{120})
                      ),
                      int64_t{4}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("flags"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{12})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("bits"), sexp(al_sym("or"), al_sym("bits"), int64_t{2}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{3}), int64_t{3}),
                    sexp(
                      al_sym(">="),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{8})
                      ),
                      int64_t{45}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("bits"), sexp(al_sym("or"), al_sym("bits"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("h"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), int64_t{1}), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          al_sym("ch"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h"))
        ),
        sexp(al_sym("ret"), al_sym("bits"))
      )
    )
  );
}

/// Emit the issuer's bounded drain before it destroys a Phase 3 ring.
[[nodiscard]] AlVal xa_acr_p3_retire_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_p3_discard_sq",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4240}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4256}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("head"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
            )
          ),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head"), int64_t{0})
            )
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("tail"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("i"), al_sym("end")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{80})
                )
              ),
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{24}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{6})
                  )
                )
              ),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
                )
              ),
              sexp(
                al_sym("id"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{32})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{47}),
              sexp(
                al_sym("call"),
                "rt_acr_zc_cqe",
                al_sym("r"),
                al_sym("id"),
                int64_t{-125},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{10}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_udp_cqe_record",
                      al_sym("r"),
                      sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1}),
                      al_sym("id")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("a"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("a")),
                      int64_t{32},
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                        int64_t{12}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("a")),
                      int64_t{24},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4264},
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("r")),
                          int64_t{4264}
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{46}, int64_t{-1})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("i"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("i"), int64_t{1}), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          al_sym("tail"),
          int64_t{0},
          sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_cancel",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("head"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
          ),
          sexp(
            al_sym("seq"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("head")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0")),
          sexp(al_sym("retry"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_sqe",
          al_sym("r"),
          al_sym("seq"),
          int64_t{14},
          int64_t{-1},
          al_sym("id"),
          sexp(al_sym("xor"), al_sym("id"), int64_t{-1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{256},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{256}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("tail")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("seq"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("retry"), int64_t{4}),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("call"),
            "rt_acr_uring_enter",
            al_sym("r"),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("wake"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_harvest_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("wake")
            )
          ),
          sexp(al_sym("set!"), al_sym("retry"), sexp(al_sym("+"), al_sym("retry"), int64_t{1}))
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("tail")),
          int64_t{0},
          sexp(
            al_sym("load-acq"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("head")),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_cancel_writes",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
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
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4240}
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16}),
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{24}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{24},
                int64_t{1}
              ),
              sexp(
                al_sym("set!"),
                al_sym("wake"),
                sexp(
                  al_sym("call"),
                  "rt_acr_p3_cancel",
                  al_sym("sb"),
                  al_sym("r"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
                  al_sym("wake")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("p"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4240}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_p3_retire",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4240}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4264}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_udp_spill_all", al_sym("r")),
          sexp(al_sym("ret"), al_sym("wake0"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4304},
        int64_t{1}
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4312}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_udp_spill_all", al_sym("r")),
          sexp(al_sym("ret"), al_sym("wake0"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4256}
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("wake"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_harvest_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("wake")
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("wake"),
          sexp(
            al_sym("call"),
            "rt_acr_p3_cancel_writes",
            al_sym("sb"),
            al_sym("r"),
            al_sym("wake")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_p3_cancel",
                al_sym("sb"),
                al_sym("r"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
                al_sym("wake")
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("a"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_uring_harvest_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("wake")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4240}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4264}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{10000000}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("wake"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_harvest_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("wake")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_udp_spill_all", al_sym("r")),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  );
}

/// Emit ring creation, per-shard ring setup, queue reset and deferred ring enable.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_setup_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_uring_open", sexp(sexp(al_sym("multi"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("test_gen"),
      al_sym("i64"),
      sexp(
        al_sym("call"),
        "rt_acr_parse_env_u64",
        sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_test_gen")),
        int64_t{25},
        int64_t{0},
        int64_t{0},
        int64_t{2147483646}
      )
    ),
    sexp(
      al_sym("test_fail"),
      al_sym("i64"),
      sexp(
        al_sym("call"),
        "rt_acr_parse_env_u64",
        sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_test_fail")),
        int64_t{32},
        int64_t{0},
        int64_t{0},
        int64_t{2147483646}
      )
    ),
    sexp(
      al_sym("p"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{120}))
    ),
    sexp(
      al_sym("probe"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{136}))
    ),
    sexp(
      al_sym("ops"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("multi"), int64_t{0}),
        int64_t{15},
        int64_t{8}
      )
    ),
    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("while"),
    sexp(al_sym("<"), al_sym("i"), int64_t{120}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("p")),
      al_sym("i"),
      int64_t{0}
    ),
    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("p")),
      int64_t{8},
      sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("or"), al_sym("mode"), int64_t{64}))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_acr_sys_io_uring_setup", int64_t{256}, al_sym("p"))
    ),
    sexp(
      al_sym("feat"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{20})
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(al_sym("set!"), al_sym("i"), int64_t{0}), sexp(
    al_sym("while"),
    sexp(
      al_sym("<"),
      al_sym("i"),
      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("ops"), int64_t{3}))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("probe")),
      al_sym("i"),
      int64_t{0}
    ),
    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("cancel"), al_sym("i64"), sexp(al_sym("-"), al_sym("ops"), int64_t{1})),
      sexp(
        al_sym("off"),
        al_sym("i64"),
        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cancel"), int64_t{3}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("feat"), int64_t{258}), int64_t{258}),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("call"),
            "rt_acr_sys_io_uring_register",
            al_sym("fd"),
            int64_t{8},
            al_sym("probe"),
            al_sym("ops")
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("probe")),
              int64_t{1}
            )
          ),
          al_sym("ops")
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("probe")),
              int64_t{64}
            )
          ),
          int64_t{6}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("probe")),
              al_sym("off")
            )
          ),
          al_sym("cancel")
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("probe")),
                int64_t{66}
              )
            ),
            int64_t{1}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("probe")),
                sexp(al_sym("+"), al_sym("off"), int64_t{2})
              )
            ),
            int64_t{1}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_acr_sys_io_uring_enter",
              al_sym("fd"),
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("ne"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
      )
    ),
    sexp(
      al_sym("nc"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{4})
      )
    ),
    sexp(
      al_sym("arr"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{64})
      )
    ),
    sexp(
      al_sym("cqe"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{100})
      )
    ),
    sexp(
      al_sym("sl"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("*"), al_sym("ne"), int64_t{4}))
    ),
    sexp(
      al_sym("cl"),
      al_sym("i64"),
      sexp(al_sym("+"), al_sym("cqe"), sexp(al_sym("*"), al_sym("nc"), int64_t{16}))
    ),
    sexp(al_sym("one"), al_sym("i64"), sexp(al_sym("and"), al_sym("feat"), int64_t{1})),
    sexp(
      al_sym("slen"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("one"), int64_t{0}),
          sexp(al_sym(">"), al_sym("cl"), al_sym("sl"))
        ),
        al_sym("cl"),
        al_sym("sl")
      )
    ),
    sexp(al_sym("elen"), al_sym("i64"), sexp(al_sym("*"), al_sym("ne"), int64_t{64})),
    sexp(al_sym("r"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<="), al_sym("ne"), int64_t{0}),
      sexp(al_sym(">"), al_sym("ne"), int64_t{256}),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), al_sym("ne"), sexp(al_sym("-"), al_sym("ne"), int64_t{1})),
        int64_t{0}
      ),
      sexp(al_sym("<"), al_sym("nc"), al_sym("ne")),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), al_sym("nc"), sexp(al_sym("-"), al_sym("nc"), int64_t{1})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(
    al_sym("set!"),
    al_sym("r"),
    sexp(
      al_sym("sys"),
      al_sym("mmap"),
      int64_t{0},
      int64_t{8192},
      int64_t{3},
      int64_t{34},
      int64_t{-1},
      int64_t{0}
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("r"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{0},
    al_sym("fd")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{32},
    al_sym("slen")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{40},
    al_sym("cl")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{48},
    al_sym("elen")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{224},
    sexp(al_sym("+"), al_sym("r"), int64_t{384})
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{232},
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
      int64_t{1},
      int64_t{0}
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("r")),
    int64_t{240},
    al_sym("mode")
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{8192}), int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4184},
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_batch_on")),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("sq"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("mmap"),
          int64_t{0},
          al_sym("slen"),
          int64_t{3},
          int64_t{1},
          al_sym("fd"),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("sq"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{8},
      al_sym("sq")
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("cq"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("one"), int64_t{0}),
            al_sym("sq"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("cl"),
              int64_t{3},
              int64_t{1},
              al_sym("fd"),
              int64_t{134217728}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("cq"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{16},
        al_sym("cq")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("es"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("elen"),
              int64_t{3},
              int64_t{1},
              al_sym("fd"),
              int64_t{268435456}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("es"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{24},
          al_sym("es")
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cq"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{16})
        ),
        sexp(
          al_sym("sm"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("sq"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{48})
                  )
                )
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("cm"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("cq"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{88})
                  )
                )
              ),
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), al_sym("sm"), sexp(al_sym("-"), al_sym("ne"), int64_t{1})),
          sexp(al_sym("!="), al_sym("cm"), sexp(al_sym("-"), al_sym("nc"), int64_t{1})),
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
                  sexp(
                    al_sym("+"),
                    al_sym("sq"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{52})
                    )
                  )
                ),
                int64_t{0}
              )
            ),
            al_sym("ne")
          ),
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
                  sexp(
                    al_sym("+"),
                    al_sym("cq"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{92})
                    )
                  )
                ),
                int64_t{0}
              )
            ),
            al_sym("nc")
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{56},
        sexp(
          al_sym("+"),
          al_sym("sq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{40})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{64},
        sexp(
          al_sym("+"),
          al_sym("sq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{44})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{168},
        sexp(
          al_sym("+"),
          al_sym("sq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{56})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{72},
        sexp(al_sym("+"), al_sym("sq"), al_sym("arr"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{80},
        al_sym("sm")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{88},
        al_sym("ne")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{96},
        sexp(
          al_sym("+"),
          al_sym("cq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{80})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{104},
        sexp(
          al_sym("+"),
          al_sym("cq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{84})
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{112},
        sexp(al_sym("+"), al_sym("cq"), al_sym("cqe"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{120},
        al_sym("cm")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{136},
        sexp(
          al_sym("+"),
          al_sym("cq"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{96})
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{128},
      al_sym("test_gen")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{160},
      al_sym("test_fail")
    ),
    sexp(al_sym("ret"), al_sym("r"))
  ))))), sexp(
    al_sym("routine"),
    "rt_acr_uring_init_shards",
    sexp(sexp(al_sym("shards"), al_sym("i64")), sexp(al_sym("ns"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ring"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_uring_open", int64_t{0}, int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ring"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("i"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1})),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sb"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_dispose",
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{40},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("shards"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
            ),
            int64_t{40},
            al_sym("ring")
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_queue_locked",
    sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("last"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{56})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{96},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{56},
        al_sym("w")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("last"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{48},
            al_sym("w")
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("last")),
          int64_t{96},
          al_sym("w")
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_enable_locked",
    sexp(sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{232}),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_sys_io_uring_register",
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
            int64_t{12},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216},
            int64_t{1}
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{232},
      int64_t{1}
    ),
    sexp(al_sym("ret"), int64_t{1})
  ));
}

/// Emit ring mode probing, SQE reservation, flushing and the overflow SQ queue.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_queue_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_uring_probe_mode",
      sexp(sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("android"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_uring_open", int64_t{1}, al_sym("mode"))
              ),
              sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("r"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_acr_uring_enable_locked", al_sym("r")),
                      int64_t{0}
                    ),
                    sexp(al_sym("call"), "rt_acr_sys_eventfd2", int64_t{1}, int64_t{526336}),
                    int64_t{-1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                    sexp(al_sym("arg"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24}))
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_sqe",
                    al_sym("r"),
                    int64_t{0},
                    int64_t{6},
                    al_sym("ev"),
                    int64_t{4294967297LL},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i32"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
                    ),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{100000000}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("arg"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("arg"), int64_t{8}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("arg"),
                    int64_t{16},
                    sexp(al_sym("ptr->i64"), al_sym("ts"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym(">="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_sys_io_uring_enter",
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
                          int64_t{1},
                          int64_t{1},
                          int64_t{9},
                          sexp(al_sym("ptr->i64"), al_sym("arg")),
                          int64_t{24}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i32"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("c"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{112})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0}),
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{12})
                              ),
                              int64_t{2}
                            ),
                            int64_t{0}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{1})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("ev"))
              )
            ),
            sexp(al_sym("ret"), al_sym("ok"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_choose_mode",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_acr_parse_env_u64",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_defer")),
              int64_t{25},
              int64_t{1},
              int64_t{0},
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_probe_mode", int64_t{12800}),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{12801})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_uring_probe_mode", int64_t{768}),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{769})
      ),
      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_acr_uring_probe_mode", int64_t{0}))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_probe_multi",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_acr_uring_choose_mode"), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_put_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym(">="),
            sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
            sexp(al_sym("call"), "rt_acr_uring_batch_limit", al_sym("r"))
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_flush_locked", al_sym("r")),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("st"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_sqe",
          al_sym("r"),
          al_sym("tail"),
          al_sym("op"),
          al_sym("fd"),
          al_sym("arg"),
          al_sym("id")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}))
        ),
        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_pending",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i32"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i32"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
                ),
                int64_t{0}
              )
            )
          ),
          int64_t{4294967295LL}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_batch_limit",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{88})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_enter",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("minc"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("len"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_sys_io_uring_enter",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
              al_sym("n"),
              al_sym("minc"),
              al_sym("flags"),
              al_sym("arg"),
              al_sym("len")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-17}),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_eexist")),
            int64_t{0},
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_flush_locked",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enter",
                  al_sym("r"),
                  al_sym("n"),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym(">"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{256}),
                      int64_t{0}
                    ),
                    int64_t{1},
                    int64_t{0}
                  ),
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-16}),
              sexp(
                al_sym("set!"),
                al_sym("rc"),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enter",
                  al_sym("r"),
                  al_sym("n"),
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-4})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216},
                  int64_t{1}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("n"),
            sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r"))
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_clear_queue",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("first"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("r"), int64_t{384}))
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("first"), int64_t{0})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("b"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{0})
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("b"), int64_t{4096}),
            sexp(al_sym("set!"), al_sym("b"), al_sym("next"))
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("first"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("first"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{224},
          sexp(al_sym("+"), al_sym("r"), int64_t{384})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_enqueue_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{224})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            al_sym("n"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("b"), sexp(al_sym("+"), al_sym("r"), int64_t{384})),
              int64_t{229},
              int64_t{255}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  int64_t{4096},
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("next"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216},
                  int64_t{1}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("b")),
              int64_t{0},
              al_sym("next")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{224},
              al_sym("next")
            ),
            sexp(al_sym("set!"), al_sym("b"), al_sym("next")),
            sexp(al_sym("set!"), al_sym("n"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("entry"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("b"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{4})
                )
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("entry"), int64_t{0}, al_sym("id")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("entry"), int64_t{8}, al_sym("out"))
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("b")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("n"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("id"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{256},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{256}),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("id"), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{288},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{288}),
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Emit submission, cross-thread kicks, eventfd draining and fd unwatch/forget.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_submit_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_uring_stage_batch_locked",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("+"), al_sym("r"), int64_t{384})),
          sexp(
            al_sym("owner"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
          ),
          sexp(
            al_sym("tbl"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("b"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{8})
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("entry"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("b"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("id"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("entry"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("id"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("call"),
                        "rt_acr_uring_put_locked",
                        al_sym("r"),
                        int64_t{14},
                        int64_t{-1},
                        sexp(al_sym("xor"), al_sym("id"), int64_t{-1}),
                        al_sym("id")
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("and"), al_sym("id"), int64_t{4611686018427387904LL}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_upb_sqe_locked",
                          al_sym("r"),
                          al_sym("id"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("entry"), int64_t{8})
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("fd"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
                        ),
                        sexp(
                          al_sym("sp"),
                          al_sym("i64"),
                          sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("sp")),
                                int64_t{16}
                              ),
                              int64_t{65535}
                            ),
                            al_sym("owner")
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24}),
                            al_sym("id")
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("arg"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("shl"),
                                  sexp(al_sym("or"), int64_t{8219}, sexp(al_sym("load"), al_sym("i64"), al_sym("entry"), int64_t{8})),
                                  int64_t{32}
                                ),
                                int64_t{1}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("call"),
                                "rt_acr_uring_put_locked",
                                al_sym("r"),
                                int64_t{6},
                                al_sym("fd"),
                                al_sym("arg"),
                                al_sym("id")
                              ),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sp")),
                            int64_t{48},
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("r")),
                            int64_t{264},
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{264}),
                              int64_t{1}
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("b"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("b")), int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_clear_queue", al_sym("r")),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_submit_locked",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tk"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{288})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_stage_batch_locked", al_sym("sb"), al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_flush_locked", al_sym("r")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_acr_uring_drain_locked", al_sym("r"), al_sym("tk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_poll_submit_locked",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4184}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{256}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{312}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r"))
      ),
      sexp(al_sym("tailcall"), "rt_acr_uring_stage_batch_locked", al_sym("sb"), al_sym("r"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_local_p",
      sexp(sexp(al_sym("sb"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cw"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                  int64_t{1}
                ),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_kick",
      sexp(sexp(al_sym("sb"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("owner"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("owner"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("warr"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("warr"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("target"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("warr"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("owner"), int64_t{1}), int64_t{192})
                    )
                  )
                ),
                sexp(al_sym("fence")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("target")),
                      int64_t{176}
                    ),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("mode"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("target"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("target"), al_sym("mode"))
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
          sexp(al_sym("one"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{16})
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("one"), int64_t{0}, int64_t{1}),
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
                sexp(al_sym("ptr->i64"), al_sym("one")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("sys"),
                al_sym("write"),
                al_sym("fd"),
                sexp(al_sym("ptr->i64"), al_sym("one")),
                int64_t{8}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_evfd_drain",
      sexp(sexp(al_sym("sb"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{16})
          ),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("buf"), int64_t{8})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("buf"), int64_t{8})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_unwatch_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("sp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{32})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{40})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{40},
            al_sym("n")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{184},
            al_sym("n")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{32},
            al_sym("p")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{48},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sp")),
          int64_t{56},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_cancel_token_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_acr_uring_enqueue_locked",
        al_sym("r"),
        sexp(al_sym("xor"), al_sym("id"), int64_t{-1}),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_forget_locked",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("owner"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
          ),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("owner"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
            )
          ),
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("r"), int64_t{0}),
            sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("fd"), int64_t{65536})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("id"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24})
            ),
            sexp(
              al_sym("armed"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48})
            ),
            sexp(
              al_sym("q"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_forget_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("fd")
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
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4272}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("q"),
              sexp(
                al_sym("or"),
                al_sym("q"),
                sexp(al_sym("call"), "rt_acr_udp_forget", al_sym("sb"), al_sym("r"), al_sym("fd"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("q"), int64_t{2}), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("id"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("q"), int64_t{1}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_unwatch_locked", al_sym("r"), al_sym("sp")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{208},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{208}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("armed"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("id")),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{248},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{248}),
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("q"), int64_t{1}),
              sexp(al_sym("=="), al_sym("armed"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r")),
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216}
            )
          )
        )
      )
    )
  );
}

/// Emit multishot watch arming, refresh, writer release and ring migration.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_watch_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_uring_watch_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("fd"), int64_t{65536}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old_id"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old_id"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                al_sym("out"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{56})
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("old_id")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{128}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("id"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), al_sym("gen"), int64_t{17}),
              sexp(al_sym("+"), al_sym("fd"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("gen"), int64_t{8796093022208LL}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216},
              int64_t{1}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_uring_enqueue_locked",
              al_sym("r"),
              al_sym("id"),
              al_sym("out")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24}),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("old"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{184})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{32},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{40},
                al_sym("old")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("old"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("old")),
                  int64_t{32},
                  al_sym("sp")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{184},
                al_sym("sp")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{64}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{4},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{4})
                      ),
                      int64_t{1}
                    ),
                    int64_t{2147483647}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("or"), al_sym("st"), int64_t{64}))
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{24},
            al_sym("id")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{48},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{56},
            al_sym("out")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{128},
          al_sym("gen")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{192},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{192}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("inject"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("inject"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{160},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("inject"), int64_t{1}),
                int64_t{-1},
                sexp(al_sym("-"), al_sym("inject"), int64_t{1})
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_refresh_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("more"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8})
          ),
          sexp(al_sym("active"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("out"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
              int64_t{2}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("active"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("out"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24}),
                  int64_t{4}
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("!="), al_sym("out"), int64_t{0}), sexp(al_sym("break")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("w"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("more"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_uring_unwatch_locked", al_sym("r"), al_sym("sp"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("more"), int64_t{0}),
            sexp(al_sym("!="), al_sym("active"), int64_t{0})
          ),
          sexp(
            al_sym("call"),
            "rt_acr_uring_watch_locked",
            al_sym("r"),
            al_sym("sp"),
            al_sym("fd"),
            al_sym("out")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_writer_left_locked",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("w"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
            int64_t{2}
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24}),
              int64_t{4}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
            ),
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{56}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_acr_uring_refresh_locked",
                al_sym("r"),
                al_sym("sp"),
                al_sym("fd"),
                int64_t{2}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_migrate_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4104}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4240}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4256}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
          sexp(al_sym("ret"), al_sym("wake0"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0")),
          sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{184})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{24},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{0},
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
                ),
                int64_t{-224}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("sp"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{40})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("wake"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_retire_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("wake")
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{48},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                  int64_t{2}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{112},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_reactor_epoll_link_locked",
                          al_sym("sb"),
                          al_sym("w"),
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("w")),
                          int64_t{48},
                          al_sym("rc")
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("w")),
                          int64_t{0},
                          al_sym("wake")
                        ),
                        sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
                          int64_t{0}
                        ),
                        sexp(al_sym("call"), "rt_acr_reactor_heap_push", al_sym("sb"), al_sym("w"))
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{40},
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{104}
              ),
              int64_t{0}
            ),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  );
}

/// Emit CQE harvesting, ring retirement, the bridge poll and completion readiness probes.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_harvest_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_uring_harvest_locked", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("r"), al_sym("i64")),
    sexp(al_sym("wake0"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("ch"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
    ),
    sexp(
      al_sym("h"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ch")), int64_t{0})
      )
    ),
    sexp(
      al_sym("end"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("cq"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{112})
    ),
    sexp(
      al_sym("cm"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{120})
    ),
    sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
    sexp(
      al_sym("owner"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
    ),
    sexp(
      al_sym("tbl"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
        int64_t{0}
      )
    ),
    sexp(al_sym("more_count"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
  ), sexp(al_sym("while"), sexp(al_sym("!="), al_sym("h"), al_sym("end")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("p"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            al_sym("cq"),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), al_sym("cm")), int64_t{4})
          )
        )
      ),
      sexp(
        al_sym("id"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
      ),
      sexp(
        al_sym("rev"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{8})
        )
      ),
      sexp(
        al_sym("more"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{12})
          ),
          int64_t{2}
        )
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("h"),
      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), int64_t{1}), int64_t{4294967295LL})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("id"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{176},
          int64_t{2}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rev"), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216},
            int64_t{1}
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("id"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{256},
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{256}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rev"), int64_t{-114}),
          sexp(
            al_sym("call"),
            "rt_acr_uring_cancel_token_locked",
            al_sym("r"),
            sexp(al_sym("xor"), al_sym("id"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("rev"), int64_t{0}),
              sexp(al_sym("!="), al_sym("rev"), int64_t{-2})
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216},
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), al_sym("id"), int64_t{4611686018427387904LL}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("wake"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_cqe_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("id"),
            al_sym("rev"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{12})
            ),
            al_sym("wake")
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("more"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{264},
        sexp(
          al_sym("-"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{264}),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
        ),
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("fd"), int64_t{65536}),
            sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{16}
              ),
              int64_t{65535}
            ),
            al_sym("owner")
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24}),
            al_sym("id")
          )
        ),
        sexp(al_sym("continue"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rev"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216},
            int64_t{1}
          ),
          sexp(al_sym("break"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("more"), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("more_count"),
          sexp(al_sym("+"), al_sym("more_count"), int64_t{1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8})
          ),
          sexp(al_sym("taken"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
              ),
              sexp(
                al_sym("em"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{2}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), al_sym("rev")), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{24}), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), int64_t{1}), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{8192}), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("taken"), sexp(al_sym("or"), al_sym("taken"), al_sym("em"))),
                  sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{48},
                    al_sym("rev")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{0},
                    al_sym("wake")
                  ),
                  sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_reactor_cache_edge_locked",
          al_sym("sp"),
          sexp(al_sym("and"), al_sym("rev"), int64_t{-5}),
          al_sym("taken")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("more"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{56}),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_uring_refresh_locked",
            al_sym("r"),
            al_sym("sp"),
            al_sym("fd"),
            al_sym("more")
          )
        )
      )
    )
  )), sexp(
    al_sym("set!"),
    al_sym("wake"),
    sexp(
      al_sym("call"),
      "rt_acr_upb_flush_dirty_locked",
      al_sym("sb"),
      al_sym("r"),
      al_sym("wake")
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4328}
      ),
      int64_t{0}
    ),
    sexp(
      al_sym("set!"),
      al_sym("wake"),
      sexp(al_sym("call"), "rt_acr_udp_flush", al_sym("sb"), al_sym("r"), al_sym("wake"))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("more_count"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{200},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{200}),
          al_sym("more_count")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{272},
        int64_t{1}
      )
    )
  ), sexp(
    al_sym("store-rel"),
    al_sym("i32"),
    sexp(al_sym("i64->ptr"), al_sym("ch")),
    int64_t{0},
    sexp(al_sym("trunc"), al_sym("i32"), al_sym("h"))
  ), sexp(al_sym("ret"), al_sym("wake")))), sexp(
    al_sym("routine"),
    "rt_acr_uring_retire",
    sexp(sexp(al_sym("sb"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("held"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("wake"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), al_sym("held"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{48}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{88},
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            al_sym("ok"),
            sexp(al_sym("set!"), al_sym("held"), int64_t{1}),
            sexp(al_sym("spin-hint"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("r"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{216}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("wake"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_migrate_locked",
              al_sym("sb"),
              al_sym("r"),
              int64_t{0}
            )
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{88},
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_upb_accept_release", al_sym("sb")),
      sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_bridge_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("bridge"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{176})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("bridge"), int64_t{1}),
        sexp(al_sym("ret"), al_sym("wake0"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("epfd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
          ),
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0")),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bridge"), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("call"),
                "rt_acr_sys_epoll_pwait",
                al_sym("epfd"),
                al_sym("buf"),
                int64_t{64},
                int64_t{0},
                int64_t{0},
                int64_t{8}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("ready"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_reactor_dispatch_locked",
              al_sym("sb"),
              al_sym("buf"),
              al_sym("n"),
              al_sym("wake")
            ),
            sexp(al_sym("set!"), al_sym("wake"), al_sym("ready")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("info"), int64_t{1}), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_reactor_evfd_drain", al_sym("sb"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_acr_uring_put_locked",
              al_sym("r"),
              int64_t{6},
              al_sym("epfd"),
              sexp(al_sym("shl"), int64_t{1}, int64_t{32}),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{176},
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_cq_ready",
    sexp(sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("load-acq"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
            ),
            int64_t{0}
          )
        ),
        int64_t{1},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_needs_enter",
    sexp(sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{168})
            ),
            int64_t{0}
          )
        ),
        int64_t{6}
      )
    )
  ));
}

/// Emit the GETEVENTS wait, the bounded spin and peer ring polling.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_wait_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_uring_wait",
    sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("ns"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_acr_uring_submit_wait",
      al_sym("r"),
      int64_t{0},
      al_sym("ns")
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_submit_wait",
    sexp(
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("ns"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("ns"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("arg"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ts"),
            int64_t{0},
            sexp(al_sym("sdiv"), al_sym("ns"), int64_t{1000000000})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ts"),
            int64_t{8},
            sexp(al_sym("urem"), al_sym("ns"), int64_t{1000000000})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("arg"), int64_t{0}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("arg"), int64_t{8}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("arg"),
            int64_t{16},
            sexp(al_sym("ptr->i64"), al_sym("ts"))
          ),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_enter",
              al_sym("r"),
              al_sym("n"),
              int64_t{1},
              int64_t{9},
              sexp(al_sym("ptr->i64"), al_sym("arg")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("call"),
            "rt_acr_uring_enter",
            al_sym("r"),
            al_sym("n"),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ns"), int64_t{0}), int64_t{0}, int64_t{1}),
            int64_t{1},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
          sexp(al_sym("!="), al_sym("rc"), int64_t{-62}),
          sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
          sexp(al_sym("!="), al_sym("rc"), int64_t{-16})
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{216},
          int64_t{1}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_handoff_locked",
    sexp(sexp(al_sym("sb"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4112}
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_batch_wait_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("ns"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4160},
      sexp(
        al_sym("+"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4160}
        ),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4168},
      sexp(
        al_sym("+"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4168}
        ),
        al_sym("n")
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4112},
      int64_t{1}
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
    sexp(
      al_sym("call-void"),
      "rt_acr_uring_submit_wait",
      al_sym("r"),
      al_sym("n"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("ns"), int64_t{0}),
          sexp(al_sym(">"), al_sym("ns"), int64_t{1000000})
        ),
        int64_t{1000000},
        al_sym("ns")
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("left"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_submit_wait",
          al_sym("r"),
          al_sym("left"),
          int64_t{0}
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{216},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_acr_p3_discard_sq", al_sym("r")),
        sexp(
          al_sym("store-rel"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
          ),
          int64_t{0},
          sexp(
            al_sym("load-acq"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
            ),
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4112},
      int64_t{0}
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_spin",
    sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("ns"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{272}),
          int64_t{0}
        ),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("ns"), int64_t{0}),
          sexp(al_sym("<"), al_sym("ns"), int64_t{50000})
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{272},
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ch"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
          )
        ),
        sexp(
          al_sym("ct"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
          )
        ),
        sexp(
          al_sym("sqf"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{168})
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("and"),
          sexp(al_sym("<"), al_sym("i"), int64_t{8}),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i32"), al_sym("ch"), int64_t{0}),
            sexp(al_sym("load-acq"), al_sym("i32"), al_sym("ct"), int64_t{0})
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i32"), al_sym("sqf"), int64_t{0})
              ),
              int64_t{6}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("spin-hint")),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_uring_peer_locked", sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(al_sym("wake"), al_sym("i64"), int64_t{0}),
    sexp(
      al_sym("raw"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{176}),
          int64_t{1}
        ),
        int64_t{0},
        int64_t{1}
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
      sexp(
        al_sym("cursor"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{280})
      ),
      sexp(
        al_sym("w"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cursor"), int64_t{0}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0}),
          al_sym("cursor")
        )
      ),
      sexp(
        al_sym("pfds"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
      ),
      sexp(
        al_sym("waiters"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
      ),
      sexp(
        al_sym("ts"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("visited"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("w"), int64_t{0}),
        sexp(al_sym("<"), al_sym("visited"), int64_t{64})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("kind"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
            sexp(al_sym("=="), al_sym("kind"), int64_t{6}),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("kind"), int64_t{8}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_udp_peer_p",
                  al_sym("r"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("n"), int64_t{3})),
              sexp(
                al_sym("em"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24}),
                    int64_t{65535}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("waiters")),
              al_sym("off"),
              al_sym("w")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pfds")),
              al_sym("off"),
              sexp(
                al_sym("or"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16}),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("or"),
                    al_sym("em"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), int64_t{1}), int64_t{0})
                      ),
                      int64_t{8192},
                      int64_t{0}
                    )
                  ),
                  int64_t{32}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("raw"), int64_t{1})
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("w"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
      ),
      sexp(
        al_sym("set!"),
        al_sym("visited"),
        sexp(al_sym("+"), al_sym("visited"), int64_t{1})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{280},
      al_sym("w")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("ts")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("ts")),
      int64_t{8},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("n"), int64_t{0}),
        sexp(
          al_sym(">"),
          sexp(
            al_sym("sys"),
            al_sym("ppoll"),
            al_sym("pfds"),
            al_sym("n"),
            al_sym("ts"),
            int64_t{0},
            int64_t{8}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rev"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i16"),
                    sexp(al_sym("i64->ptr"), al_sym("pfds")),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}), int64_t{6})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rev"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ready"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("waiters")),
                      sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_unlink_locked",
                  al_sym("whd"),
                  al_sym("ready")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_uring_writer_left_locked",
                  al_sym("sb"),
                  al_sym("ready")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ready")),
                      int64_t{112}
                    ),
                    int64_t{8}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_udp_peer_fallback",
                    al_sym("sb"),
                    al_sym("r"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ready")),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ready")),
                        int64_t{64}
                      ),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ready")),
                  int64_t{48},
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ready")),
                          int64_t{112}
                        ),
                        int64_t{6}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ready")),
                          int64_t{112}
                        ),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{1}), int64_t{0}),
                      int64_t{-1000},
                      int64_t{-9}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{32}), int64_t{0}),
                      int64_t{-9},
                      al_sym("rev")
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ready")),
                  int64_t{0},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("ready"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("buf"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_sys_epoll_pwait",
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8}),
            al_sym("buf"),
            int64_t{64},
            int64_t{0},
            int64_t{0},
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("n"), int64_t{0}),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("ready"), al_sym("i64")), sexp(al_sym("_info"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_acr_reactor_dispatch_locked",
            al_sym("sb"),
            al_sym("buf"),
            al_sym("n"),
            al_sym("wake")
          ),
          sexp(al_sym("set!"), al_sym("wake"), al_sym("ready"))
        )
      )
    )
  ), sexp(al_sym("ret"), al_sym("wake")))));
}

/// Emit hit-adaptive zero-syscall micro-recheck for active green actors parking on an inline io_uring shard.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_repoll_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_uring_repoll",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("self_act"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("stc"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
        ),
        sexp(
          al_sym("bud"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("bud"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pc"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128096})),
                  int64_t{0}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128096})),
            int64_t{0},
            al_sym("pc")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pc"), int64_t{15}), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("bud"), int64_t{2})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ch"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
            )
          ),
          sexp(
            al_sym("ct"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
            )
          ),
          sexp(
            al_sym("sqf"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{168})
            )
          ),
          sexp(al_sym("round"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("round"), al_sym("bud")),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("acr-lib"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("s"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("s"), int64_t{24}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{8}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{80}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{130304})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym(">"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128064})),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128072})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("self_act")),
                      int64_t{216}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("self_act")),
                      int64_t{192}
                    ),
                    int64_t{2}
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cqr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("ch"), int64_t{0}),
                        sexp(al_sym("load-acq"), al_sym("i32"), al_sym("ct"), int64_t{0})
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("ne"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load-acq"), al_sym("i32"), al_sym("sqf"), int64_t{0})
                      ),
                      int64_t{6}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("cqr"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("ne"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("bud"), int64_t{3}),
                        sexp(al_sym("+"), al_sym("bud"), int64_t{1}),
                        int64_t{3}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("cqr"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0})
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("spin-hint")),
              sexp(al_sym("spin-hint")),
              sexp(al_sym("spin-hint")),
              sexp(al_sym("spin-hint")),
              sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("round"), sexp(al_sym("+"), al_sym("round"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{128088})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  ));
}

/// Emit the worker inline poll, cancel slots, SQE fill and waiter token lookup.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_inline_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_uring_inline_poll", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("r"), al_sym("i64")),
    sexp(al_sym("ns"), al_sym("i64")),
    sexp(al_sym("own"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(al_sym("wake"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("may_wait"), al_sym("i64"), al_sym("ns")),
    sexp(al_sym("pass"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("own"), int64_t{0}),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{176}),
        int64_t{1}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{392}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{312}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("ns"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4200}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{216}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{136})
          ),
          int64_t{0}
        ),
        sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
      ),
      sexp(
        al_sym("=="),
        sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_uring_spin", al_sym("r"), al_sym("ns"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
            int64_t{0}
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), al_sym("ns")),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i32"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{136})
              ),
              int64_t{0}
            ),
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0})
    )
  ), sexp(
    al_sym("while"),
    sexp(al_sym("<"), al_sym("pass"), int64_t{2}),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
        int64_t{0}
      ),
      sexp(
        al_sym("set!"),
        al_sym("wake"),
        sexp(
          al_sym("call"),
          "rt_acr_uring_harvest_locked",
          al_sym("sb"),
          al_sym("r"),
          al_sym("wake")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("own"), int64_t{0}),
        sexp(al_sym("!="), al_sym("may_wait"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_upb_accept_idle_locked", al_sym("sb"), al_sym("r"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("own"), int64_t{0}),
        sexp(al_sym("!="), al_sym("pass"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4184}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{392}),
          int64_t{0}
        )
      ),
      sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("own"), int64_t{0}),
        sexp(al_sym("=="), al_sym("pass"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym(">="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_uring_enable_locked", al_sym("r")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bridge"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{176})
          ),
          sexp(
            al_sym("queued"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{392})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("bridge"), int64_t{2}),
          sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("bridge"), int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("wake"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_bridge_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("wake")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("queued"), int64_t{0}),
            sexp(al_sym("!="), al_sym("bridge"), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{312}),
              int64_t{0}
            )
          ),
          sexp(al_sym("call"), "rt_acr_uring_poll_submit_locked", al_sym("sb"), al_sym("r"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_acr_uring_batch_wait_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("n"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("wake"), int64_t{0}),
                  al_sym("may_wait"),
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pass"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{216}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_uring_harvest_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("wake")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{176}),
                int64_t{2}
              ),
              sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{392}
                ),
                int64_t{0}
              ),
              sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{392}
                ),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0})
            )
          )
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
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("<"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{136})
            ),
            int64_t{0}
          ),
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("wake"),
          sexp(
            al_sym("call"),
            "rt_acr_uring_migrate_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("wake")
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("own"), int64_t{0}),
        sexp(al_sym("=="), al_sym("wake"), int64_t{0}),
        sexp(
          al_sym(">"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("wake"),
        sexp(al_sym("call"), "rt_acr_uring_peer_locked", al_sym("sb"), al_sym("r"))
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("own"), int64_t{0}),
        sexp(al_sym("!="), al_sym("pass"), int64_t{0}),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
            int64_t{0}
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("wake"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
      sexp(al_sym("set!"), al_sym("may_wait"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
          int64_t{0}
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("may_wait"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), al_sym("may_wait")),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(al_sym("set!"), al_sym("pass"), int64_t{1})
  ), sexp(al_sym("ret"), al_sym("wake")))));
}

/// Emit cancel slot lookup, SQE encoding and waiter token allocation.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_token_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_uring_cancel_slot",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("+"), al_sym("r"), int64_t{144}))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
                al_sym("id")
              ),
              sexp(al_sym("ret"), al_sym("slot"))
            ),
            sexp(al_sym("set!"), al_sym("slot"), al_sym("w"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_cancel_done",
      sexp(
        sexp(al_sym("slot"), al_sym("i64")),
        sexp(al_sym("clear"), al_sym("i64")),
        sexp(al_sym("wake"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("state"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72}),
              sexp(al_sym("xor"), al_sym("clear"), int64_t{-1})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{72},
          al_sym("state")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("state"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("wake"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          al_sym("wake")
        ),
        sexp(al_sym("ret"), al_sym("w"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_sqe",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("tail"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              al_sym("tail"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{80})
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{24}),
                sexp(al_sym("shl"), al_sym("slot"), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("arr"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{72}),
                sexp(al_sym("shl"), al_sym("slot"), int64_t{2})
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{13}),
              sexp(al_sym("or"), al_sym("op"), sexp(al_sym("shl"), al_sym("arg"), int64_t{16})),
              al_sym("op")
            ),
            sexp(al_sym("shl"), al_sym("fd"), int64_t{32})
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{16},
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("op"), int64_t{7}),
              sexp(al_sym("=="), al_sym("op"), int64_t{14})
            ),
            al_sym("arg"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("p"),
          int64_t{24},
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("op"), int64_t{13}),
            sexp(al_sym("shl"), int64_t{526336}, int64_t{32}),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{6}),
              al_sym("arg"),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{32}, al_sym("id")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{40}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{48}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{56}, int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("arr"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("slot"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_find_locked",
      sexp(sexp(al_sym("whd"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{4294967295LL}), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_reactor_shard_ptr", al_sym("fd")),
            sexp(al_sym("-"), al_sym("whd"), int64_t{24})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_acr_reactor_fd_iter", al_sym("whd"), al_sym("fd")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), al_sym("c0"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("w"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
                  al_sym("id")
                ),
                sexp(al_sym("ret"), al_sym("w"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("w"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("noff"))),
                  int64_t{0}
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_token_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{128})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("gen"), int64_t{2147483646}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("gen"), int64_t{1}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{152},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("token"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("gen"), int64_t{32}),
                  sexp(al_sym("+"), al_sym("fd"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{152}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_find_locked",
                      sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
                      al_sym("token")
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_cancel_slot",
                      al_sym("r"),
                      sexp(al_sym("xor"), al_sym("token"), int64_t{-1})
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{128},
                  al_sym("gen")
                ),
                sexp(al_sym("ret"), al_sym("token"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Emit deferred relative-timeout arming and shard deadline expiry under the shard lock.
// local
[[nodiscard]] AlVal xa_acr_reactor_expire_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_reactor_arm_rel_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("now"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("sb")),
      int64_t{80},
      sexp(
        al_sym("and"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}),
        int64_t{-3}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
        sexp(
          al_sym("cur"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
            int64_t{0}
          )
        ),
        sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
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
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            ),
            sexp(
              al_sym("tns"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{144}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tns"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{88}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{4611686018427387904LL}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{32},
                  sexp(al_sym("+"), al_sym("now"), al_sym("tns"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{144},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("call"), "rt_acr_reactor_heap_push", al_sym("sb"), al_sym("cur")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("cur")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{112}
                        ),
                        int64_t{2}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_uring_writer_left_locked",
                        al_sym("sb"),
                        al_sym("cur")
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{48},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{0},
                      al_sym("wake")
                    ),
                    sexp(al_sym("set!"), al_sym("wake"), al_sym("cur"))
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{144},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("cur")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{112}
                    ),
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_writer_left_locked",
                    al_sym("sb"),
                    al_sym("cur")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{48},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{0},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("cur"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
        )
      ),
      sexp(al_sym("ret"), al_sym("wake"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_reactor_expire_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("now"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("hint"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
              int64_t{0}
            ),
            int64_t{32},
            int64_t{40}
          )
        ),
        sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
        sexp(
          al_sym("wake"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80}),
                  int64_t{2}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("call"),
              "rt_acr_reactor_arm_rel_locked",
              al_sym("sb"),
              al_sym("now"),
              al_sym("wake0")
            ),
            al_sym("wake0")
          )
        ),
        sexp(
          al_sym("hp"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
        ),
        sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym(">"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{104}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("cnt"), int64_t{256}),
            sexp(
              al_sym(">"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hp")), int64_t{0}),
              al_sym("now")
            )
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hp")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144}),
                int64_t{0}
              ),
              sexp(al_sym("<"), al_sym("now"), int64_t{4611686018427387904LL})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("adl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("now"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{32},
                al_sym("adl")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{144},
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_reactor_heap_down",
                al_sym("hp"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{104}
                ),
                int64_t{0},
                al_sym("adl"),
                al_sym("w")
              ),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
              sexp(al_sym("continue"))
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
              int64_t{2}
            ),
            sexp(al_sym("call-void"), "rt_acr_uring_writer_left_locked", al_sym("sb"), al_sym("w"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
              int64_t{8}
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_udp_wait_cancelled",
              al_sym("sb"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_uring_cancel_locked",
              al_sym("sb"),
              al_sym("w"),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_reactor_fd_et_locked", al_sym("fd")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_rearm_or_del_locked",
                  al_sym("whd"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8}),
                  al_sym("fd")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{48},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{0},
                al_sym("wake")
              ),
              sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("next"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{104}
                ),
                int64_t{0}
              ),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hp")), int64_t{0}),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), al_sym("hint"))),
          int64_t{0},
          al_sym("next")
        ),
        sexp(al_sym("ret"), al_sym("next"), al_sym("wake"))
      )
    )
  ));
}

/// Emit SQ staging of parked waiters and ring failure fallback under the shard lock.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_stage_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_uring_stage_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("tail0"), al_sym("i64")),
      sexp(al_sym("arm"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("tail"), al_sym("i64"), al_sym("tail0")),
        sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0")),
        sexp(
          al_sym("left"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{88})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("arm"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_uring_sqe",
            al_sym("r"),
            al_sym("tail"),
            int64_t{6},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8}),
            sexp(al_sym("shl"), int64_t{1}, int64_t{32}),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("tail"), sexp(al_sym("+"), al_sym("tail"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("left"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("w"), int64_t{0}), sexp(al_sym("break"))),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{96})
              ),
              sexp(
                al_sym("id"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{48},
              al_sym("n")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{56},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("id"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("id"), int64_t{-1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{0},
                    al_sym("wake")
                  ),
                  sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("slot"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_uring_cancel_slot", al_sym("r"), al_sym("id"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{72}),
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("wake"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_uring_cancel_done",
                        al_sym("slot"),
                        int64_t{6},
                        al_sym("wake")
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_uring_sqe",
                        al_sym("r"),
                        al_sym("tail"),
                        int64_t{7},
                        int64_t{-1},
                        sexp(al_sym("xor"), al_sym("id"), int64_t{-1}),
                        al_sym("id")
                      ),
                      sexp(al_sym("set!"), al_sym("tail"), sexp(al_sym("+"), al_sym("tail"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1})),
                      sexp(
                        al_sym("set!"),
                        al_sym("wake"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_uring_cancel_done",
                          al_sym("slot"),
                          int64_t{4},
                          al_sym("wake")
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("fd"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                  ),
                  sexp(
                    al_sym("token"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_token_locked",
                      al_sym("sb"),
                      al_sym("r"),
                      al_sym("fd")
                    )
                  ),
                  sexp(
                    al_sym("inject"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{104},
                  al_sym("token")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_uring_sqe",
                  al_sym("r"),
                  al_sym("tail"),
                  int64_t{6},
                  al_sym("fd"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{24}),
                      int64_t{65535}
                    ),
                    int64_t{32}
                  ),
                  al_sym("token")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("inject"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{160},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("inject"), int64_t{1}),
                      int64_t{-1},
                      sexp(al_sym("-"), al_sym("inject"), int64_t{1})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("tail"), sexp(al_sym("+"), al_sym("tail"), int64_t{1})),
                sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1}))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i32"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
        ),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("tail"))
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("-"), al_sym("tail"), al_sym("tail0")),
        al_sym("wake"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
            int64_t{0}
          ),
          int64_t{0},
          int64_t{1}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_fail",
    sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
        sexp(al_sym("wake"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{96})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
                int64_t{-1}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
              )
            ),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{144})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{0},
              al_sym("wake")
            ),
            sexp(al_sym("set!"), al_sym("wake"), al_sym("w")),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{48},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{56},
        int64_t{0}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{112},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_reactor_epoll_link_locked",
                        al_sym("sb"),
                        al_sym("w"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{48},
                        al_sym("rc")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{0},
                        al_sym("wake")
                      ),
                      sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
                        int64_t{0}
                      ),
                      sexp(al_sym("call"), "rt_acr_reactor_heap_push", al_sym("sb"), al_sym("w"))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{32},
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{104}
            ),
            int64_t{0}
          ),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{96})
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        int64_t{40},
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake"))
    )
  ));
}

/// Emit the dedicated oneshot ring reactor thread loop.
// local
[[nodiscard]] AlVal xa_acr_reactor_uring_entry_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_uring_entry", sexp(sexp(al_sym("sb"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("r"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40})
    ),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0})
    ),
    sexp(
      al_sym("epfd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
    ),
    sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
    sexp(
      al_sym("sh"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
    ),
    sexp(
      al_sym("st"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
    ),
    sexp(
      al_sym("ch"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
    ),
    sexp(
      al_sym("ct"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
    ),
    sexp(
      al_sym("cq"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{112})
    ),
    sexp(
      al_sym("cm"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{120})
    ),
    sexp(
      al_sym("overflow"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{136})
    ),
    sexp(
      al_sym("evbuf"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024}))
    ),
    sexp(
      al_sym("arg"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
    ),
    sexp(
      al_sym("ts"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(
      al_sym("retry_ts"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(al_sym("arm"), al_sym("i64"), int64_t{1}),
    sexp(al_sym("retries"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("failed"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("retry_ts")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("retry_ts")),
    int64_t{8},
    int64_t{1000000}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("arg")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("arg")),
    int64_t{8},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("arg")),
    int64_t{16},
    al_sym("ts")
  ), sexp(al_sym("while"), sexp(al_sym("=="), al_sym("failed"), int64_t{0}), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("wake"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("submit"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("more"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("next"), al_sym("i64"), int64_t{0})
    ),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("overflow")),
          int64_t{0}
        ),
        sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
      ),
      sexp(al_sym("set!"), al_sym("failed"), int64_t{1})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ch")), int64_t{0})
          )
        ),
        sexp(
          al_sym("t0"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("ct")),
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("h"), al_sym("t0")),
        sexp(al_sym("set!"), al_sym("retries"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("failed"), int64_t{0}),
          sexp(al_sym("!="), al_sym("h"), al_sym("t0"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("cq"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), al_sym("cm")), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("id"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
            ),
            sexp(
              al_sym("res"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("id"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("res"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_sys_epoll_pwait",
                      al_sym("epfd"),
                      al_sym("evbuf"),
                      int64_t{64},
                      int64_t{0},
                      int64_t{0},
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("ready"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))),
                    sexp(
                      al_sym("call"),
                      "rt_acr_reactor_dispatch_locked",
                      al_sym("sb"),
                      al_sym("evbuf"),
                      al_sym("n"),
                      al_sym("wake")
                    ),
                    sexp(al_sym("set!"), al_sym("wake"), al_sym("ready")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("info"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_reactor_evfd_drain", al_sym("sb"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("n"), int64_t{-4})
                    ),
                    sexp(al_sym("set!"), al_sym("failed"), int64_t{1})
                  )
                ),
                sexp(al_sym("set!"), al_sym("arm"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("id"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("res"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("res"), int64_t{-2}),
                  sexp(al_sym("!="), al_sym("res"), int64_t{-114})
                ),
                sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("slot"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_uring_cancel_slot", al_sym("r"), al_sym("id"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("wake"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_uring_cancel_done",
                        al_sym("slot"),
                        int64_t{2},
                        al_sym("wake")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_uring_find_locked", al_sym("whd"), al_sym("id"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("w"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("res"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{48},
                        al_sym("res")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{0},
                        al_sym("wake")
                      ),
                      sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("slot"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_uring_cancel_slot",
                          al_sym("r"),
                          sexp(al_sym("xor"), al_sym("id"), int64_t{-1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("wake"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_uring_cancel_done",
                          al_sym("slot"),
                          int64_t{1},
                          al_sym("wake")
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
          al_sym("set!"),
          al_sym("h"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), int64_t{1}), int64_t{4294967295LL})
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i32"),
        sexp(al_sym("i64->ptr"), al_sym("ch")),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("h"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("failed"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
              sexp(
                al_sym("sample"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  int64_t{9223372036854775807LL},
                  al_sym("now")
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("deadline"), al_sym("i64")), sexp(al_sym("ready"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_expire_locked",
                  al_sym("sb"),
                  al_sym("sample"),
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("next"), al_sym("deadline")),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("ready"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("next"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("next"), al_sym("sample"))
                ),
                sexp(al_sym("break"))
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake")),
              sexp(al_sym("set!"), al_sym("wake"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tail"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("st")), int64_t{0})
              )
            ),
            sexp(
              al_sym("head"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("sh")),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("head"), al_sym("tail")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
              sexp(
                al_sym("let-mv"),
                sexp(
                  sexp(al_sym("count"), al_sym("i64")),
                  sexp(al_sym("ready"), al_sym("i64")),
                  sexp(al_sym("backlog"), al_sym("i64"))
                ),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_stage_locked",
                  al_sym("sb"),
                  al_sym("r"),
                  al_sym("tail"),
                  al_sym("arm"),
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("submit"), al_sym("count")),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("ready")),
                sexp(
                  al_sym("set!"),
                  al_sym("more"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
                      int64_t{0}
                    ),
                    int64_t{1},
                    al_sym("backlog")
                  )
                ),
                sexp(al_sym("set!"), al_sym("arm"), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("submit"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("-"), al_sym("tail"), al_sym("head")),
                  int64_t{4294967295LL}
                )
              ),
              sexp(al_sym("set!"), al_sym("more"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
    sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("failed"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("flags"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("ap"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("alen"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("minc"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("more"), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("minc"), int64_t{0}),
            sexp(al_sym("!="), al_sym("next"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(al_sym("-"), al_sym("next"), sexp(al_sym("call"), "rt_acr_now_ns"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("minc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{0},
                  sexp(al_sym("sdiv"), al_sym("ns"), int64_t{1000000000})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts")),
                  int64_t{8},
                  sexp(al_sym("urem"), al_sym("ns"), int64_t{1000000000})
                ),
                sexp(al_sym("set!"), al_sym("flags"), int64_t{9}),
                sexp(al_sym("set!"), al_sym("ap"), al_sym("arg")),
                sexp(al_sym("set!"), al_sym("alen"), int64_t{24})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("minc"), int64_t{0}),
            sexp(al_sym("=="), al_sym("submit"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i32"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{168})
                    ),
                    int64_t{0}
                  )
                ),
                int64_t{6}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("continue"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_io_uring_enter",
                al_sym("fd"),
                al_sym("submit"),
                al_sym("minc"),
                al_sym("flags"),
                al_sym("ap"),
                al_sym("alen")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-16})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("retries"),
                sexp(al_sym("+"), al_sym("retries"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("retries"), int64_t{64}),
                sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("retry_ts"), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("retries"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-62})
                ),
                sexp(al_sym("set!"), al_sym("failed"), int64_t{1})
              )
            )
          )
        )
      )
    )
  )), sexp(al_sym("call-void"), "rt_acr_uring_fail", al_sym("sb"), al_sym("r")), sexp(al_sym("tailcall"), "rt_acr_reactor_entry", al_sym("sb")))));
}

/// Return the optional ring backends: dedicated oneshot or worker-integrated multishot.
/// Inline ring metadata: +168 SQ flags pointer, +176 bridge (0 new, 1 armed, 2 ready), +184 watch list,
/// +192/+200/+208 ADD/MORE/forget counters, +216 retirement requested, +224 queue tail block,
/// +232 enabled, +240 setup flags, +248 foreign forgets, +256 undrained cancels, +264 live kernel polls,
/// +272 spin credit, +288/+296 cancel tickets taken/drained, +304 stalled-owner mark (drained ticket + 1),
/// +312 close drain requested, +320..+376 and +4064..+4088 completion I/O (src/xa_acr_uring_pbuf.aln),
/// +384 first queue block (229 entries, ending at +4064).
[[nodiscard]] AlVal xa_acr_reactor_uring_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_uring_setup_routines(),
      xa_acr_reactor_uring_queue_routines(),
      xa_acr_reactor_uring_submit_routines(),
      xa_acr_reactor_uring_watch_routines(),
      xa_acr_reactor_uring_harvest_routines(),
      xa_acr_reactor_uring_wait_routines(),
      xa_acr_reactor_uring_repoll_routines(),
      xa_acr_reactor_uring_inline_routines(),
      xa_acr_reactor_uring_token_routines(),
      xa_acr_reactor_expire_routines(),
      xa_acr_reactor_uring_stage_routines(),
      xa_acr_reactor_uring_entry_routines()
    )
  );
}

/// Return the close-release routines: a ring owner's multishot poll pins its socket until that owner runs the cancel.
[[nodiscard]] AlVal xa_acr_reactor_close_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_uring_drain_locked",
    sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("tk"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("live"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{264})
        ),
        sexp(
          al_sym("left"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{240}),
                int64_t{8192}
              ),
              int64_t{0}
            ),
            int64_t{0},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("live"), int64_t{0}),
                  int64_t{0},
                  al_sym("live")
                ),
                int64_t{3}
              ),
              int64_t{4}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{312}),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
              int64_t{4}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{312},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{296},
        al_sym("tk")
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_uring_close_sync",
    sexp(
      sexp(al_sym("sp"), al_sym("i64")),
      sexp(al_sym("moved"), al_sym("i64")),
      sexp(al_sym("req"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("shs"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("moved"), int64_t{0}),
            int64_t{1},
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("moved"), int64_t{0}),
                al_sym("sp"),
                sexp(al_sym("+"), al_sym("shs"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
              )
            ),
            sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("tk"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("own"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("bad"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
          sexp(
            al_sym("set!"),
            al_sym("r"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
                int64_t{0}
              ),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("bad"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{216}
                  ),
                  int64_t{0}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("bad"), int64_t{0}),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{232}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("req"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{296}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{288})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{312},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("tk"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{288})
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("own"),
                sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("own"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("tk"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("own"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{392}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{312}),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("bad"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_acr_uring_submit_locked", al_sym("sb"), al_sym("r")),
                      int64_t{0}
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("bad"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sb"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tk"), int64_t{0}),
              sexp(al_sym("=="), al_sym("own"), int64_t{0})
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_uring_await_ack",
              al_sym("sb"),
              al_sym("r"),
              al_sym("tk")
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_uring_await_ack", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("r"), al_sym("i64")),
    sexp(al_sym("tk"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("ts"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(
        al_sym("warr"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("w"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("warr"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("+"),
            al_sym("warr"),
            sexp(
              al_sym("*"),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
                int64_t{1}
              ),
              int64_t{192}
            )
          )
        )
      ),
      sexp(
        al_sym("cw"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("wid"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cw"), int64_t{0}),
          int64_t{-1},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72})
        )
      ),
      sexp(
        al_sym("me"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("wid"), int64_t{0}),
            sexp(
              al_sym(">="),
              al_sym("wid"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
                int64_t{0}
              )
            )
          ),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), al_sym("wid"), int64_t{7})
          )
        )
      ),
      sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("t0"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("tp"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("tick"), al_sym("i64"), int64_t{-1}),
      sexp(al_sym("now"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("bad"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("done"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("ts")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("ts")),
      int64_t{8},
      int64_t{20000}
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), al_sym("done"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("i"), int64_t{64}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("t0"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("t0"), al_sym("now"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("i"), int64_t{64}),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{176}
              ),
              int64_t{2}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{144}
              ),
              al_sym("tick")
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("tp"), al_sym("now")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("tick"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{144}
              )
            )
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("on"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48}),
                al_sym("r")
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ack"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("on"), int64_t{0}),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{296}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("bad"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("on"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                ),
                int64_t{0}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("done"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("on"), int64_t{0}),
              sexp(al_sym("!="), al_sym("bad"), int64_t{0}),
              sexp(al_sym(">="), sexp(al_sym("-"), al_sym("ack"), al_sym("tk")), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{304}),
                sexp(al_sym("+"), al_sym("ack"), int64_t{1})
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("done"), int64_t{0}),
            sexp(al_sym("!="), al_sym("t0"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("now"), al_sym("t0")),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("now"), al_sym("t0")), int64_t{1000000000}),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("now"), al_sym("tp")), int64_t{50000000})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{304},
              sexp(al_sym("+"), al_sym("ack"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("done"), int64_t{1})
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("bad"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_acr_uring_retire", al_sym("sb"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(al_sym("!="), al_sym("me"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_close_sync",
          al_sym("me"),
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(al_sym("<"), al_sym("i"), int64_t{64})
        ),
        sexp(al_sym("spin-hint"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(al_sym(">="), al_sym("i"), int64_t{64}),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{255}), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(al_sym(">="), al_sym("i"), int64_t{64})
        ),
        sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0})
      ),
      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
    )
  )));
}

