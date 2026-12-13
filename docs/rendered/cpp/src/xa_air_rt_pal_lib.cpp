// [Alien pure view (cpp) | 29 fns, 0 structs | 0 effectful]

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

/// Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_lifecycle_state() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_abi_version",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_lock_acquire",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_lifecycle_lock"))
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
      "rt_lib_lock_release",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_lifecycle_lock")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_set_init_err",
      sexp(sexp(al_sym("src_i"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("src_i"), int64_t{0}),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), int64_t{255}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("b"),
                      al_sym("i8"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src_i"), al_sym("i"))),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{0}),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("i"))),
                    int64_t{0},
                    al_sym("b")
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("i"))),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_free_perm_slabs",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head")),
                  int64_t{0}
                )
              )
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
                    al_sym("sz"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("sz")),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end")),
              int64_t{0},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_free_scratch",
      sexp(sexp(al_sym("sc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("sc"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{0})
          ),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{16})
          ),
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{24})
          ),
          sexp(
            al_sym("oe"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{32})
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{48})
          ),
          sexp(
            al_sym("rcap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sc")), int64_t{56})
          ),
          sexp(
            al_sym("nc"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2152})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym(">"), al_sym("nsz"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("ns"), al_sym("nsz"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("os"),
            sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym(">"), al_sym("rcap"), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("rb"),
            sexp(al_sym("shl"), al_sym("rcap"), int64_t{3})
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_poa_drop",
          sexp(al_sym("+"), al_sym("sc"), int64_t{2672})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("nc"), int64_t{64}),
          sexp(al_sym("set!"), al_sym("nc"), int64_t{64})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ci"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("ci"), al_sym("nc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("sc"), int64_t{2160}),
                    sexp(al_sym("shl"), al_sym("ci"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("ch"),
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
                sexp(al_sym("!="), al_sym("ch"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("ch"), int64_t{16384})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{32},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{48},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sc")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2136})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2144})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2152})),
          int64_t{0},
          int64_t{0}
        )
      )
    )
  );
}

/// Release orphan messages and detach actors during lifecycle transitions.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_messages_and_actors() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_release_msgs",
      sexp(sexp(al_sym("head"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), al_sym("head")),
              sexp(
                al_sym("oh"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_orphan_msgs"))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(al_sym("!="), al_sym("cur"), int64_t{1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  ),
                  sexp(
                    al_sym("fl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("ab"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), al_sym("fl"), int64_t{3746994889972252672LL}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("done"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), al_sym("done"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("old"),
                            al_sym("i64"),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("oh"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          al_sym("old")
                        ),
                        sexp(
                          al_sym("let-mv"),
                          sexp(sexp(al_sym("o2"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                          sexp(
                            al_sym("cas"),
                            al_sym("i64"),
                            al_sym("oh"),
                            int64_t{0},
                            al_sym("old"),
                            al_sym("cur")
                          ),
                          sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("set!"), al_sym("done"), int64_t{1}))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ab"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("ab"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_drain_orphans",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("oh"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_orphan_msgs"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("oh"), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("xchg"), al_sym("i64"), al_sym("oh"), int64_t{0}, int64_t{0})
                )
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
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("cur")),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_free_orphans_raw",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_orphan_msgs")),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("nsz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  int64_t{16384},
                  int64_t{4096}
                )
              )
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
                    al_sym("ab"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("ab"), al_sym("nsz")),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("ab"))
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_actor_detach",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("act"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
              sexp(
                al_sym("lid"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{0}),
                  int64_t{4294967295LL}
                )
              ),
              sexp(
                al_sym("alp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_actor_lock"))
              ),
              sexp(
                al_sym("slot"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023}), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("mlp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("act"), int64_t{48}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("alp"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("slot"), int64_t{0})
                ),
                sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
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
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("cur"), al_sym("act")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slot"), int64_t{0}, al_sym("nxt")),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("prev")),
                          int64_t{8},
                          al_sym("nxt")
                        )
                      ),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("alp"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("mlp"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{40}, int64_t{0}),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("mlp"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("stash"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{24})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{24}, int64_t{0}),
              sexp(al_sym("call-void"), "rt_lib_release_msgs", al_sym("stash"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_lib_release_msgs",
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_actor_detach_nopar",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"))
    )
  );
}

/// Allocate, initialize, and destroy library thread contexts.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_thread_contexts() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_tc_free",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tc"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("eb_tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("eb_cap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("eb_tab"), int64_t{0}),
            sexp(al_sym(">"), al_sym("eb_cap"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ei"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ei"), al_sym("eb_cap")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("est"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("eb_tab"), sexp(al_sym("shl"), al_sym("ei"), int64_t{6}))
                        ),
                        int64_t{0}
                      ),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("est"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("est"), int64_t{3})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("_rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_lib_eb_revoke_slot",
                          al_sym("tc"),
                          al_sym("ei"),
                          int64_t{1},
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(al_sym("progn"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ei"), sexp(al_sym("+"), al_sym("ei"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("_mu"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_munmap_raw",
                    al_sym("eb_tab"),
                    sexp(al_sym("shl"), al_sym("eb_cap"), int64_t{6})
                  )
                )
              ),
              sexp(al_sym("progn"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("eb_tab"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
              int64_t{0},
              int64_t{0}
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
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("hi"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{62}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                      sexp(al_sym("shl"), al_sym("hi"), int64_t{4})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{0},
                  int64_t{7}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
            )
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70048})),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70048})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_lib_err_active_add", int64_t{-1})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{40}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_actor_detach", al_sym("act"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
          int64_t{0},
          int64_t{0}
        )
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70064})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70064})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{74224})),
          int64_t{0},
          int64_t{0}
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
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sz"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{24},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{32},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("sz"), int64_t{4096}),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("sz"))
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
      sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{1}),
      sexp(
        al_sym("call-void"),
        "rt_lib_free_scratch",
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69640})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{120})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("rcap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{136})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym(">"), al_sym("rcap"), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("rb"),
            sexp(al_sym("shl"), al_sym("rcap"), int64_t{3})
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{40})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("oe"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{48})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("os"),
            sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("as"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{64})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ae"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("as"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("ae"), al_sym("as"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("as"),
            sexp(al_sym("-"), al_sym("ae"), al_sym("as"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{16})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ne"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{24})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_pal_munmap_raw",
            al_sym("ns"),
            sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tc"), int64_t{131072})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_tc_destroy",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tc"), int64_t{0}), sexp(al_sym("ret"))),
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
          sexp(al_sym("call-void"), "rt_lib_lock_release")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_alloc_tc_raw",
      sexp(sexp(al_sym("non_main"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_stack_limit_raw"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slim"), int64_t{-1}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{131072})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("tc"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nur"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{4194304})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nur"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nur"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tc"), int64_t{131072}),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{0},
              al_sym("tc")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{16})),
              int64_t{0},
              al_sym("nur")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{24})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("nur"), int64_t{4194304})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{32})),
              int64_t{0},
              int64_t{4194304}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{80})),
              int64_t{0},
              int64_t{4194304}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{272})),
              int64_t{0},
              al_sym("non_main")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0},
              int64_t{3}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
              int64_t{0},
              al_sym("slim")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70016})),
              int64_t{0},
              al_sym("nur")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70024})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("nur"), int64_t{4194304})
            ),
            sexp(al_sym("ret"), al_sym("tc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_init_main_tc",
      sexp(
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("nursery_bytes"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nur"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_pal_mmap_anon_raw", al_sym("nursery_bytes"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("nur"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("nur"), int64_t{-4096})
          ),
          sexp(al_sym("call-void"), "rt_pal_exit", int64_t{1})
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
          int64_t{0},
          al_sym("nursery_bytes")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("end"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("nur"), al_sym("nursery_bytes"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("nur")),
          sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("end")),
          sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("nursery_bytes")),
          sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("nursery_bytes")),
          sexp(al_sym("tc-store"), al_sym("ffi-saved-hp"), al_sym("nur")),
          sexp(al_sym("tc-store"), al_sym("ffi-saved-hl"), al_sym("end")),
          sexp(al_sym("hp-set"), al_sym("nur")),
          sexp(al_sym("hl-set"), al_sym("end"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argc")),
          int64_t{0},
          al_sym("argc")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
          int64_t{0},
          al_sym("argv")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
          int64_t{0},
          int64_t{-7046029254386353131LL}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tab"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{135168})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("tab"), int64_t{-4096})
            ),
            sexp(al_sym("call-void"), "rt_pal_exit", int64_t{1})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
            int64_t{0},
            al_sym("tab")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
          int64_t{0},
          sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_str_empty"), int64_t{2})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tv"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_intern_buf",
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sym_t")),
                    int64_t{2}
                  ),
                  int64_t{16}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
            int64_t{0},
            al_sym("tv")
          )
        ),
        sexp(al_sym("tc-store"), al_sym("ffi-saved-hp"), sexp(al_sym("hp-get"))),
        sexp(al_sym("tc-store"), al_sym("ffi-saved-hl"), sexp(al_sym("hl-get"))),
        sexp(al_sym("tc-store"), al_sym("ffi-tramp-prev"), int64_t{1})
      )
    )
  );
}

/// Initialize shared globals and roll back partial library initialization.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_init_and_rollback() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_init_globals_on_tc",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
        int64_t{0},
        int64_t{-7046029254386353131LL}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{135168})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("tab"), int64_t{-4096})
          ),
          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
          int64_t{0},
          al_sym("tab")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
        int64_t{0},
        sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_str_empty"), int64_t{2})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tv"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_intern_buf",
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sym_t")),
                  int64_t{2}
                ),
                int64_t{16}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
          int64_t{0},
          al_sym("tv")
        )
      ),
      sexp(al_sym("call-void"), "xa_init_program"),
      sexp(al_sym("call-void"), "rt_freeze_const_globals")
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_release_globals",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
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
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ffi_state_root")),
            int64_t{0},
            int64_t{7}
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_lib_free_orphans_raw"),
          sexp(al_sym("call-void"), "rt_lib_free_perm_slabs"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("_dr"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_slab_pool_op", int64_t{2}, int64_t{0}, int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_pal_futex_table_destroy")
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_init_rollback",
      sexp(sexp(al_sym("itc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-1})),
        sexp(
          al_sym("acr-lib"),
          sexp(al_sym("tailcall"), "rt_acr_lib_init_rollback", al_sym("itc"))
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("src"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_stop_threads"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("itc"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("itc"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("src"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-3})
            ),
            sexp(al_sym("call-void"), "rt_lib_release_globals"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_do_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-1})),
        sexp(
          al_sym("portable"),
          sexp(al_sym("call-void"), "rt_pal_init_fsgsbase"),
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
                sexp(al_sym("ret"), int64_t{-4})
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
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("rb"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_lib_init_rollback", al_sym("itc"))
                      ),
                      sexp(al_sym("eb"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("rb"), int64_t{-1}),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("eb")), int64_t{0}),
                          int64_t{8534075464491299923LL}
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("eb")), int64_t{8})
                          ),
                          int64_t{1818653285}
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{-4})
                    ),
                    sexp(al_sym("ret"), al_sym("rb"))
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("itc"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("krc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "pthread_key_create",
                      int64_t{0},
                      sexp(al_sym("sym-addr"), "rt_lib_tc_key"),
                      sexp(al_sym("sym-addr"), "rt_lib_tc_destroy")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("krc"), int64_t{0}),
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
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_lib_init_rollback", int64_t{0}))
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Serialize initialization and attach caller threads to the library runtime.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_init_and_attach() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_ensure_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-1})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("spins"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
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
                  sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_lib_lock_release"),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("st"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_owner")),
                      int64_t{0},
                      sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                      int64_t{0},
                      int64_t{2}
                    ),
                    sexp(al_sym("call-void"), "rt_lib_lock_release"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_do_init"))),
                      sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_owner")),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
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
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                          int64_t{0},
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                            int64_t{0},
                            al_sym("rc")
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_lib_lock_release"),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                          int64_t{0},
                          int64_t{-1}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("st"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_owner")),
                          int64_t{0}
                        ),
                        sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_lib_set_init_err",
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_init_reent")),
                              int64_t{2}
                            ),
                            int64_t{16}
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_lib_lock_release"),
                        sexp(al_sym("ret"), int64_t{-1})
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_lib_lock_release"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("spins"), int64_t{64}),
                      sexp(al_sym("spin-hint")),
                      sexp(al_sym("call-void"), "rt_pal_sched_yield_raw")
                    ),
                    sexp(al_sym("set!"), al_sym("spins"), sexp(al_sym("+"), al_sym("spins"), int64_t{1})),
                    sexp(al_sym("continue"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("st"), int64_t{-2}),
                    sexp(al_sym("=="), al_sym("st"), int64_t{3})
                  ),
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
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("tailcall"), "rt_lib_ensure_init")
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_attach_tc_slow",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_lib_ensure_init"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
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
              sexp(
                al_sym("call-void"),
                "rt_lib_set_init_err",
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_stopping_msg")),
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
                sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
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
                    al_sym("src"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "pthread_setspecific",
                          int64_t{0},
                          al_sym("key"),
                          al_sym("tc")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("src"), int64_t{0}),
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
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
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
                  sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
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
      )
    )
  );
}

/// Detach thread contexts and maintain thread stop bookkeeping.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_detach_and_stop_check() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_thread_detach",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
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
                sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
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
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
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
                        "pthread_setspecific",
                        int64_t{0},
                        al_sym("key"),
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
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
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sched_yield_raw",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("call-ext-raw-void"), "sched_yield", int64_t{0})),
        sexp(al_sym("portable"), sexp(al_sym("sys-void"), al_sym("sched_yield")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_thr_key_set",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70072})),
            int64_t{0},
            int64_t{1}
          ),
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
              al_sym("call-ext-raw-void"),
              "pthread_setspecific",
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                int64_t{0}
              ),
              al_sym("tc")
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_thr_key_clear",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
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
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                sexp(al_sym("=="), al_sym("st"), int64_t{3})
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
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key")),
                    al_sym("tc")
                  ),
                  sexp(
                    al_sym("call-ext-raw-void"),
                    "pthread_setspecific",
                    int64_t{0},
                    al_sym("key"),
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_stop_check",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_lib_stopping_msg"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_lib_stopping_msg"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_lib_stopping_msg"))
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Wake actors and evict pending handshakes during shutdown.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_wake_and_evict() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_wake_actors",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("alp"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
              sexp(al_sym("bkts"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_buckets")),
              sexp(al_sym("b"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("alp")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("b"), int64_t{1024}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{32},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("futex"),
                    sexp(al_sym("+"), al_sym("cur"), int64_t{32}),
                    int64_t{129},
                    int64_t{2147483647},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("alp")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("alp"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
              sexp(al_sym("bkts"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_buckets")),
              sexp(al_sym("b"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("alp")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("b"), int64_t{1024}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{32},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("futex"),
                    sexp(al_sym("+"), al_sym("cur"), int64_t{32}),
                    int64_t{129},
                    int64_t{2147483647},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("alp")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("alp"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
              sexp(al_sym("bkts"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_buckets")),
              sexp(al_sym("b"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("alp")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("b"), int64_t{1024}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{32},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_pal_futex_wake",
                    sexp(al_sym("+"), al_sym("cur"), int64_t{32}),
                    int64_t{2147483647}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("alp")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_evict_handshakes",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_hs_slots")),
              sexp(al_sym("e_bit"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{40})),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("cur"), al_sym("e_bit"))
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0},
                      al_sym("cur"),
                      sexp(al_sym("or"), al_sym("cur"), al_sym("e_bit"))
                    ),
                    sexp(
                      al_sym("if"),
                      al_sym("ok"),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("shutdown"),
                          sexp(al_sym("-"), al_sym("cur"), int64_t{1}),
                          int64_t{2}
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("sp")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("cur"), sexp(al_sym("shl"), int64_t{1}, int64_t{41}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_hs_slots")),
              sexp(al_sym("e_bit"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{40})),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("cur"), al_sym("e_bit"))
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0},
                      al_sym("cur"),
                      sexp(al_sym("or"), al_sym("cur"), al_sym("e_bit"))
                    ),
                    sexp(
                      al_sym("if"),
                      al_sym("ok"),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("shutdown"),
                          sexp(al_sym("-"), al_sym("cur"), int64_t{1}),
                          int64_t{2}
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("sp")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("cur"), sexp(al_sym("shl"), int64_t{1}, int64_t{41}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_hs_slots")),
              sexp(al_sym("e_bit"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, int64_t{40})),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("u<"), al_sym("cur"), al_sym("e_bit"))
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0},
                      al_sym("cur"),
                      sexp(al_sym("or"), al_sym("cur"), al_sym("e_bit"))
                    ),
                    sexp(
                      al_sym("if"),
                      al_sym("ok"),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("shutdown"),
                          sexp(al_sym("-"), al_sym("cur"), int64_t{1}),
                          int64_t{2}
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("sp")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("cur"), sexp(al_sym("shl"), int64_t{1}, int64_t{41}))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Reap actors and release message slab and transfer block storage.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_reap_and_free() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_reap_all",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lk"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_lock"))
              ),
              sexp(
                al_sym("hd"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_head"))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hd"), int64_t{0})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("hd"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{0}),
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
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{32}
                      )
                    ),
                    sexp(
                      al_sym("sb"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    ),
                    sexp(
                      al_sym("ssz"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{24}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                    ),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), al_sym("ssz"))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lk"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_lock"))
              ),
              sexp(
                al_sym("hd"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_head"))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hd"), int64_t{0})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("hd"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{0}),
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
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{32}
                      )
                    ),
                    sexp(
                      al_sym("sb"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    ),
                    sexp(
                      al_sym("ssz"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{24}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("h"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("tc"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{192})),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("call-void"), "rt_pal_sched_yield_raw")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                    ),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), al_sym("ssz"))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lk"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_lock"))
              ),
              sexp(
                al_sym("hd"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_head"))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("spin-hint"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hd"), int64_t{0})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("hd"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lk"), int64_t{0}, int64_t{0}),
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
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{32}
                      )
                    ),
                    sexp(
                      al_sym("sb"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    ),
                    sexp(
                      al_sym("ssz"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{24}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("h"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("tc"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{192})),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("call-void"), "rt_pal_sched_yield_raw")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                    ),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("sb"), al_sym("ssz"))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_free_msg_slabs",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_msg_slab_head")),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hd")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_msg_slab_cnt")),
          int64_t{0},
          int64_t{0}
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
              )
            ),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("nsz")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_free_xf_blks",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cls"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("cls"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_xf_blk_head"),
                  sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
                )
              ),
              sexp(
                al_sym("bytes"),
                al_sym("i64"),
                sexp(al_sym("shl"), int64_t{65536}, sexp(al_sym("shl"), al_sym("cls"), int64_t{1}))
              ),
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hd")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_xf_blk_cnt"),
                  sexp(al_sym("shl"), al_sym("cls"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{0}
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
                  )
                ),
                sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("bytes")),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cls"), sexp(al_sym("+"), al_sym("cls"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Stop and drain library pool workers before teardown.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_stop_pool() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_stop_pool",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_pool_thr")),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                int64_t{129},
                int64_t{2147483647},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{8}),
                sexp(al_sym("set!"), al_sym("nw"), int64_t{8})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ep"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("h"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                      sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
                      sexp(
                        al_sym("call-void"),
                        "rt_pal_munmap_raw",
                        sexp(al_sym("-"), al_sym("tc"), int64_t{2097152}),
                        int64_t{2097152}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_lib_free_scratch", al_sym("sc")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_free_msg_slabs"),
          sexp(al_sym("call-void"), "rt_lib_free_xf_blks"),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_pool_thr")),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_pal_futex_wake",
                sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                int64_t{2147483647}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{8}),
                sexp(al_sym("set!"), al_sym("nw"), int64_t{8})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ep"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("h"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                      sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
                      sexp(
                        al_sym("call-void"),
                        "rt_pal_munmap_raw",
                        sexp(al_sym("-"), al_sym("tc"), int64_t{2097152}),
                        int64_t{2097152}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_lib_free_scratch", al_sym("sc")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_free_msg_slabs"),
          sexp(al_sym("call-void"), "rt_lib_free_xf_blks"),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_pool_thr")),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                int64_t{129},
                int64_t{2147483647},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{8}),
                sexp(al_sym("set!"), al_sym("nw"), int64_t{8})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ep"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                    ),
                    sexp(
                      al_sym("tc"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("h"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("h")),
                      sexp(al_sym("call-void"), "rt_lib_tc_free", al_sym("tc")),
                      sexp(
                        al_sym("call-void"),
                        "rt_pal_munmap_raw",
                        sexp(al_sym("-"), al_sym("tc"), int64_t{2097152}),
                        int64_t{2097152}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{8},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_lib_free_scratch", al_sym("sc")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_free_msg_slabs"),
          sexp(al_sym("call-void"), "rt_lib_free_xf_blks"),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Stop and join library actor threads before teardown.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_stop_threads() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_stop_threads",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_lib_wake_actors"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("lfd"), int64_t{2})
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_evict_handshakes"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("waited"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("ts"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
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
              int64_t{1000000}
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("waited"), int64_t{5000}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("waited"), int64_t{63}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_lib_wake_actors"),
                  sexp(al_sym("call-void"), "rt_lib_evict_handshakes")
                )
              ),
              sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("waited"), sexp(al_sym("+"), al_sym("waited"), int64_t{1}))
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_reap_all"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd2"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("lfd2"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_stop_pool"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_lib_wake_actors"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("lfd"), int64_t{2})
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_evict_handshakes"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("waited"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("ts"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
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
              int64_t{1000000}
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("waited"), int64_t{5000}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("waited"), int64_t{63}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_lib_wake_actors"),
                  sexp(al_sym("call-void"), "rt_lib_evict_handshakes")
                )
              ),
              sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("waited"), sexp(al_sym("+"), al_sym("waited"), int64_t{1}))
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_reap_all"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd2"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("lfd2"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_stop_pool"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_lib_wake_actors"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("lfd"), int64_t{2})
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_evict_handshakes"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("waited"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("ts"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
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
              int64_t{1000000}
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("waited"), int64_t{5000}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("waited"), int64_t{63}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_lib_wake_actors"),
                  sexp(al_sym("call-void"), "rt_lib_evict_handshakes")
                )
              ),
              sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("waited"), sexp(al_sym("+"), al_sym("waited"), int64_t{1}))
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_reap_all"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfd2"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfd2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("lfd2"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_lib_stop_pool"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_stop_threads_nopar",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Finish library shutdown and retrieve the current error string.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_shutdown_and_error() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_shutdown",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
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
              sexp(al_sym("=="), al_sym("st"), int64_t{0}),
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
              sexp(al_sym("=="), al_sym("st"), int64_t{-1}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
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
              sexp(al_sym("=="), al_sym("st"), int64_t{-3}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                  int64_t{0},
                  int64_t{4}
                ),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("frc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_stop_threads"))),
                  sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("frc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                        int64_t{0},
                        int64_t{-3}
                      ),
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
                  sexp(al_sym("call-void"), "rt_lib_release_globals"),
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
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(al_sym("ret"), int64_t{-1})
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
              int64_t{3}
            ),
            sexp(al_sym("call-void"), "rt_lib_lock_release")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("src"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_stop_threads"))),
            sexp(al_sym("call-void"), "rt_lib_lock_acquire"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("src"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_count")),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(al_sym("call-void"), "rt_lib_lock_release"),
                sexp(al_sym("ret"), int64_t{-1})
              )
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
            sexp(al_sym("call-ext-raw-void"), "pthread_key_delete", int64_t{0}, al_sym("key"))
          ),
          sexp(al_sym("call-void"), "rt_lib_eb_reclaim_private"),
          sexp(al_sym("call-void"), "rt_lib_release_globals"),
          sexp(al_sym("call-void"), "rt_lib_lock_release"),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_last_error",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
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
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("eb0"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_lib_init_errbuf"))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("eb0")), int64_t{0})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("res"), al_sym("eb0"))
                )
              ),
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
                      sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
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
      )
    )
  );
}

/// Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
/// 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
/// Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_handles_rw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_bad_thread",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_ffi_trap_msg",
        sexp(al_sym("data"), "rt_d_ffi_handle_thread")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_poison_busy",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("bm"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lm"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                int64_t{0}
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{62}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("shl"), int64_t{1}, al_sym("i"))),
                int64_t{0}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                      sexp(al_sym("shl"), al_sym("i"), int64_t{4})
                    )
                  ),
                  sexp(
                    al_sym("meta"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{0},
                  sexp(nullptr)
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb")),
                  int64_t{8},
                  sexp(al_sym("or"), sexp(al_sym("and"), al_sym("meta"), int64_t{-5}), int64_t{2})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("lm"),
                  sexp(
                    al_sym("and"),
                    al_sym("lm"),
                    sexp(al_sym("xor"), sexp(al_sym("shl"), int64_t{1}, al_sym("i")), int64_t{-1})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
            int64_t{0},
            al_sym("lm")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_new",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{72704})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{62}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("meta"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("raw_g"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ffi_handle_next_gen")),
                          int64_t{0},
                          int64_t{1}
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("ng0"),
                      al_sym("i64"),
                      sexp(al_sym("and"), al_sym("raw_g"), int64_t{281474976710655LL})
                    ),
                    sexp(
                      al_sym("ng"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("ng0"), int64_t{0}),
                        int64_t{1},
                        al_sym("ng0")
                      )
                    ),
                    sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("depth"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                        sexp(al_sym("ai"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("ai"), al_sym("depth")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("ent"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("ai"), int64_t{5}))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("ent")),
                            int64_t{16},
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("ent")),
                                int64_t{16}
                              ),
                              int64_t{1}
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{0},
                    al_sym("v")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sb")),
                    int64_t{8},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("ng"), int64_t{8}), int64_t{1})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                    int64_t{0},
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                        int64_t{0}
                      ),
                      sexp(al_sym("shl"), int64_t{1}, al_sym("i"))
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("fix-word"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("ng"), int64_t{8}),
                          sexp(al_sym("+"), al_sym("i"), int64_t{1})
                        ),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_get",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_set",
      sexp(sexp(al_sym("h"), al_sym("val")), sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("depth"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                      sexp(al_sym("ai"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("ai"), al_sym("depth")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ent"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("ai"), int64_t{5}))
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ent")),
                          int64_t{16},
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("ent")),
                              int64_t{16}
                            ),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{0},
                al_sym("v")
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
            )
          )
        )
      )
    )
  );
}

/// Per-thread R1 library handle busy-transition, poison, free, and status-query primitives.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_handles_ctl() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_take",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{8},
                sexp(al_sym("or"), al_sym("meta"), int64_t{4})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                int64_t{0},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                    int64_t{0}
                  ),
                  sexp(al_sym("shl"), int64_t{1}, al_sym("slot"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_put",
      sexp(sexp(al_sym("h"), al_sym("val")), sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{7}), int64_t{5}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("depth"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                      sexp(al_sym("ai"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("ai"), al_sym("depth")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ent"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("ai"), int64_t{5}))
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ent")),
                          int64_t{16},
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("ent")),
                              int64_t{16}
                            ),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{0},
                al_sym("v")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{8},
                sexp(al_sym("and"), al_sym("meta"), int64_t{-5})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                    int64_t{0}
                  ),
                  sexp(al_sym("xor"), sexp(al_sym("shl"), int64_t{1}, al_sym("slot")), int64_t{-1})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_poison",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("meta"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{0},
                sexp(nullptr)
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{8},
                sexp(al_sym("or"), sexp(al_sym("and"), al_sym("meta"), int64_t{-5}), int64_t{2})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                    int64_t{0}
                  ),
                  sexp(al_sym("xor"), sexp(al_sym("shl"), int64_t{1}, al_sym("slot")), int64_t{-1})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73704})),
                    int64_t{0}
                  ),
                  sexp(al_sym("xor"), sexp(al_sym("shl"), int64_t{1}, al_sym("slot")), int64_t{-1})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_free",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("meta"), int64_t{1}), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{0},
                sexp(nullptr)
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{8},
                sexp(al_sym("and"), al_sym("meta"), int64_t{-8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                int64_t{0},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
                    int64_t{0}
                  ),
                  sexp(al_sym("xor"), sexp(al_sym("shl"), int64_t{1}, al_sym("slot")), int64_t{-1})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_handle_valid_p",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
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
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_handle_bad_thread")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tok"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{1})
              ),
              sexp(al_sym("wgen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
                sexp(al_sym("<"), al_sym("slot"), int64_t{0}),
                sexp(al_sym(">="), al_sym("slot"), int64_t{62}),
                sexp(al_sym("=="), al_sym("wgen"), int64_t{0})
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                    sexp(al_sym("shl"), al_sym("slot"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("meta"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("meta"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), al_sym("meta"), int64_t{8}),
                      int64_t{281474976710655LL}
                    ),
                    al_sym("wgen")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{2}), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("meta"), int64_t{4}), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{16}))
              ),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
            )
          )
        )
      )
    )
  );
}

/// R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_eb_reg",
      nullptr,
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
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_reg_ptr")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("p"))
        ),
        sexp(al_sym("ret"), sexp(al_sym("sym-addr"), "rt_ext_bytes_default_reg"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_lock",
      sexp(sexp(al_sym("reg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("reg"), int64_t{16})),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
        ),
        sexp(al_sym("call-void"), "rt_pal_sched_yield_raw")
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_unlock",
      sexp(sexp(al_sym("reg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("reg"), int64_t{16})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_pagesz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{4096})),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_pagesz"))
                )
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("c"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("c"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pg0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "getpagesize", int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("pg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("pg0"), int64_t{4096}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("and"), al_sym("pg0"), sexp(al_sym("-"), al_sym("pg0"), int64_t{1})),
                        int64_t{0}
                      )
                    ),
                    al_sym("pg0"),
                    int64_t{4096}
                  )
                )
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("pg")),
              sexp(al_sym("ret"), al_sym("pg"))
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lib_pagesz"))
                )
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("c"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("c"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pg0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "getpagesize", int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("pg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("pg0"), int64_t{4096}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("and"), al_sym("pg0"), sexp(al_sym("-"), al_sym("pg0"), int64_t{1})),
                        int64_t{0}
                      )
                    ),
                    al_sym("pg0"),
                    int64_t{4096}
                  )
                )
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("pg")),
              sexp(al_sym("ret"), al_sym("pg"))
            )
          )
        ),
        sexp(al_sym("windows"), sexp(al_sym("ret"), int64_t{4096})),
        sexp(al_sym("x86-64"), sexp(al_sym("ret"), int64_t{4096})),
        sexp(
          al_sym("portable"),
          sexp(al_sym("tailcall"), "rt_pal_auxv_query", int64_t{0}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_peek_tc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-1})),
        sexp(
          al_sym("portable"),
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
            sexp(al_sym("ret"), int64_t{-1})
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
                sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{272})),
                    int64_t{0}
                  ),
                  int64_t{2}
                ),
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
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("ret"), al_sym("tc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_get_tc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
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
            sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
              ),
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("tc0"), int64_t{0}),
                  al_sym("tc0"),
                  sexp(al_sym("call"), "rt_lib_attach_tc")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{272})),
                    int64_t{0}
                  ),
                  int64_t{2}
                ),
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
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("ret"), al_sym("tc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_ensure_f_cap",
      sexp(sexp(al_sym("reg"), al_sym("i64")), sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fcap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("reg")),
              int64_t{104}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("fcap"), al_sym("need")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ncap"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("fcap"), int64_t{0}),
                int64_t{64},
                al_sym("fcap")
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("ncap"), al_sym("need")),
            sexp(al_sym("set!"), al_sym("ncap"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("*"), al_sym("ncap"), int64_t{48})),
              sexp(
                al_sym("nbuf"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon_raw", al_sym("nbytes"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{-3})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fptr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{88}
                  )
                ),
                sexp(
                  al_sym("flen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{96}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("fptr"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("flen"), int64_t{0})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                  sexp(al_sym("i64->ptr"), al_sym("fptr")),
                  sexp(al_sym("*"), al_sym("flen"), int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fptr"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("_u"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_pal_munmap_raw",
                        al_sym("fptr"),
                        sexp(al_sym("*"), al_sym("fcap"), int64_t{48})
                      )
                    )
                  ),
                  sexp(al_sym("progn"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{88},
                al_sym("nbuf")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{104},
                al_sym("ncap")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_ensure_r_cap",
      sexp(sexp(al_sym("reg"), al_sym("i64")), sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rcap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("reg")),
              int64_t{72}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("rcap"), al_sym("need")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ncap"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rcap"), int64_t{0}),
                int64_t{64},
                al_sym("rcap")
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("ncap"), al_sym("need")),
            sexp(al_sym("set!"), al_sym("ncap"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{1}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{4})),
              sexp(
                al_sym("nbuf"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon_raw", al_sym("nbytes"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nbuf"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{-3})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rptr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{56}
                  )
                ),
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{64}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rptr"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("rlen"), int64_t{0})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                  sexp(al_sym("i64->ptr"), al_sym("rptr")),
                  sexp(al_sym("shl"), al_sym("rlen"), int64_t{4})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rptr"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("_u"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_pal_munmap_raw",
                        al_sym("rptr"),
                        sexp(al_sym("shl"), al_sym("rcap"), int64_t{4})
                      )
                    )
                  ),
                  sexp(al_sym("progn"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{56},
                al_sym("nbuf")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{72},
                al_sym("ncap")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_va() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_registry_init",
      sexp(
        sexp(al_sym("reg"), al_sym("i64")),
        sexp(al_sym("reg_size"), al_sym("i64")),
        sexp(al_sym("abi_ver"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("av"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("abi_ver"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("reg"), int64_t{0}),
            sexp(al_sym("!="), al_sym("reg_size"), int64_t{128}),
            sexp(al_sym("!="), al_sym("av"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
            sexp(
              al_sym("magic"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), int64_t{1379026264}, int64_t{32}),
                int64_t{1413634388}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rp"), int64_t{0}),
              al_sym("magic")
            ),
            sexp(al_sym("ret"), int64_t{-2})
          ),
          sexp(
            al_sym("memset"),
            al_sym("rp"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            int64_t{128}
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{8}, int64_t{549755813889LL}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{24}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{32}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{40}, int64_t{536870912}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{80}, int64_t{1}),
          sexp(al_sym("store-rel"), al_sym("i64"), al_sym("rp"), int64_t{0}, al_sym("magic")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_bind_registry",
      sexp(sexp(al_sym("reg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("reg"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
          sexp(
            al_sym("magic"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), int64_t{1379026264}, int64_t{32}),
              int64_t{1413634388}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rp"), int64_t{0}),
              al_sym("magic")
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8}),
              int64_t{549755813889LL}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rp"), int64_t{24}),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rp"), int64_t{32}),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{120}),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{-1})
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{8}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_pal_sched_yield_raw"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("st"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-2}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                  int64_t{0},
                  int64_t{0},
                  int64_t{8}
                ),
                sexp(
                  al_sym("if"),
                  al_sym("ok"),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_reg_ptr")),
                      int64_t{0},
                      al_sym("reg")
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{-2})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_disable_host_reg",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{8}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_pal_sched_yield_raw"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{6}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-2}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                  int64_t{0},
                  al_sym("st"),
                  sexp(al_sym("or"), al_sym("st"), int64_t{4})
                ),
                sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), int64_t{0}))
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{-2})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_set_va_cap",
      sexp(sexp(al_sym("cap_bytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg"))),
        sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("reg")),
          int64_t{40},
          al_sym("cap_bytes")
        ),
        sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_va_reserve",
      sexp(sexp(al_sym("byte_len"), al_sym("i64")), sexp(al_sym("out_res_id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("out_res_id"), int64_t{0}),
          sexp(al_sym("<="), al_sym("byte_len"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("byte_len"), int64_t{1073741824})
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_lib_eb_mark_used"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_pagesz")),
          sexp(al_sym("pm"), al_sym("i64"), sexp(al_sym("-"), al_sym("pg"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("byte_len"), sexp(al_sym("-"), int64_t{-1}, al_sym("pm"))),
          sexp(al_sym("ret"), int64_t{-5})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rounded"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), al_sym("byte_len"), al_sym("pm")),
                sexp(al_sym("xor"), al_sym("pm"), int64_t{-1})
              )
            ),
            sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg"))
          ),
          sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("vcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{40}
                )
              ),
              sexp(
                al_sym("vres"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("vcap"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("rounded"), al_sym("vcap")),
                sexp(al_sym("u>"), al_sym("vres"), sexp(al_sym("-"), al_sym("vcap"), al_sym("rounded")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                sexp(al_sym("ret"), int64_t{-4})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("flen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{96}
                  )
                ),
                sexp(
                  al_sym("rlen"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{64}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_lib_eb_ensure_f_cap",
                    al_sym("reg"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("flen"), al_sym("rlen")), int64_t{1})
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                  sexp(al_sym("ret"), int64_t{-3})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_lib_eb_ensure_r_cap",
                    al_sym("reg"),
                    sexp(al_sym("+"), al_sym("rlen"), int64_t{1})
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                  sexp(al_sym("ret"), int64_t{-3})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("reg")),
                      int64_t{80}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("rid"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("rid"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                    sexp(al_sym("ret"), int64_t{-5})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{80},
                  sexp(al_sym("+"), al_sym("rid"), int64_t{1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("re"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("reg")),
                            int64_t{56}
                          ),
                          sexp(al_sym("shl"), al_sym("rlen"), int64_t{4})
                        )
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("re"), int64_t{0}, al_sym("rid")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("re"), int64_t{8}, al_sym("rounded"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{64},
                  sexp(al_sym("+"), al_sym("rlen"), int64_t{1})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{48},
                  sexp(al_sym("+"), al_sym("vres"), al_sym("rounded"))
                ),
                sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("out_res_id")),
                  int64_t{0},
                  al_sym("rid")
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        )
      )
    )
  );
}

/// R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_va_rel() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_eb_reclaim_private",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_reg_ptr")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_ext_bytes_default_reg"))),
        sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{64}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("reg")),
                int64_t{96}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{56}
                )
              ),
              sexp(
                al_sym("rcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{72}
                )
              ),
              sexp(
                al_sym("fptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{88}
                )
              ),
              sexp(
                al_sym("fcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{104}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("rptr"), int64_t{0}),
                sexp(al_sym(">"), al_sym("rcap"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_ur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_munmap_raw",
                      al_sym("rptr"),
                      sexp(al_sym("shl"), al_sym("rcap"), int64_t{4})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{56},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{72},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("fptr"), int64_t{0}),
                sexp(al_sym(">"), al_sym("fcap"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_uf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_pal_munmap_raw",
                      al_sym("fptr"),
                      sexp(al_sym("*"), al_sym("fcap"), int64_t{48})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{88},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("reg")),
                  int64_t{104},
                  int64_t{0}
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_mark_used",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{8}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_pal_sched_yield_raw"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{4}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{2}), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0}),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state")),
                    int64_t{0},
                    al_sym("st"),
                    sexp(al_sym("or"), al_sym("st"), int64_t{2})
                  ),
                  sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), int64_t{0}))
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_va_release",
      sexp(sexp(al_sym("res_id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res_id"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg"))),
        sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
            sexp(
              al_sym("rptr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{56})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{64})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("rlen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("re"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{0}),
                  al_sym("res_id")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rounded"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{8})
                    ),
                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("rlen"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("last")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("le"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("last"), int64_t{4}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("re"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("re"),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{8})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{64}, al_sym("last")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("rp"),
                    int64_t{48},
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{48}),
                      al_sym("rounded")
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_va_quarantine_raw",
      sexp(
        sexp(al_sym("res_id"), al_sym("i64")),
        sexp(al_sym("foot_lo"), al_sym("i64")),
        sexp(al_sym("foot_hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("res_id"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("foot_lo"), al_sym("foot_hi"))
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg"))),
        sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
            sexp(
              al_sym("rptr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{56})
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{64})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("rlen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("re"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{0}),
                  al_sym("res_id")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rounded"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{8})
                    ),
                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("rlen"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("-"), al_sym("foot_hi"), al_sym("foot_lo")),
                      al_sym("rounded")
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                      sexp(al_sym("ret"), int64_t{-1})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("last")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("le"),
                          al_sym("ptr"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("last"), int64_t{4}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("re"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("re"),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{8})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{64}, al_sym("last")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("flen"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{96})
                      ),
                      sexp(
                        al_sym("fe"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{88}),
                            sexp(al_sym("*"), al_sym("flen"), int64_t{48})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{0}, int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{8}, int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{16}, al_sym("foot_lo")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{24}, al_sym("foot_hi")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{32}, al_sym("rounded")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{40}, int64_t{13}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("rp"),
                      int64_t{96},
                      sexp(al_sym("+"), al_sym("flen"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
        sexp(al_sym("ret"), int64_t{-1})
      )
    )
  );
}

/// R2 ext-bytes per-TC slot preparation and C-ABI register routine.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_reg() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_eb_prep_slot",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("reg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("oid"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("oid"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("got"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), al_sym("got"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("reg"), int64_t{24})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("cur"), int64_t{-1})
                  ),
                  sexp(al_sym("ret"), int64_t{-8})
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("reg"), int64_t{24})),
                    int64_t{0},
                    al_sym("cur"),
                    sexp(al_sym("+"), al_sym("cur"), int64_t{1})
                  ),
                  sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("set!"), al_sym("got"), al_sym("cur")))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
              int64_t{0},
              al_sym("got")
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tptr"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tcap"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nb"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{4096})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nb"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{-3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
              int64_t{0},
              al_sym("nb")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
              int64_t{0},
              int64_t{64}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("tcap")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
                    ),
                    int64_t{0}
                  ),
                  int64_t{255}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("i"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("tcap"), int64_t{4096}),
          sexp(al_sym("ret"), int64_t{-14})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("tcap"), int64_t{1})),
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_pal_mmap_anon_raw",
                sexp(al_sym("shl"), al_sym("ncap"), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("nb"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{-3})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("nb")),
            sexp(al_sym("i64->ptr"), al_sym("tptr")),
            sexp(al_sym("shl"), al_sym("tcap"), int64_t{6})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("_u"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_munmap_raw",
                  al_sym("tptr"),
                  sexp(al_sym("shl"), al_sym("tcap"), int64_t{6})
                )
              )
            ),
            sexp(al_sym("progn"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
            int64_t{0},
            al_sym("nb")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
            int64_t{0},
            al_sym("ncap")
          ),
          sexp(al_sym("ret"), al_sym("tcap"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_check_overlap",
      sexp(
        sexp(al_sym("reg"), al_sym("i64")),
        sexp(al_sym("tc_oid"), al_sym("i64")),
        sexp(al_sym("foot_lo"), al_sym("i64")),
        sexp(al_sym("foot_hi"), al_sym("i64")),
        sexp(al_sym("umode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
          sexp(
            al_sym("fptr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{88})
          ),
          sexp(
            al_sym("flen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{96})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("flen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("fe"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("fptr"), sexp(al_sym("*"), al_sym("i"), int64_t{48}))
                )
              ),
              sexp(
                al_sym("elo"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{16})
              ),
              sexp(
                al_sym("ehi"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), al_sym("foot_lo"), al_sym("ehi")),
                sexp(al_sym("u<"), al_sym("elo"), al_sym("foot_hi"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("umode"), int64_t{1}),
                sexp(al_sym("ret"), int64_t{-7}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ms"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{40})
                    ),
                    sexp(al_sym("em"), al_sym("i64"), sexp(al_sym("and"), al_sym("ms"), int64_t{3})),
                    sexp(
                      al_sym("es"),
                      al_sym("i64"),
                      sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("ms"), int64_t{2}), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("em"), int64_t{1}),
                      sexp(al_sym("=="), al_sym("es"), int64_t{3}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{0}),
                        al_sym("tc_oid")
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{-7})
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_register",
      sexp(
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("blen"), al_sym("i64")),
        sexp(al_sym("owner_tag"), al_sym("i64")),
        sexp(al_sym("umode_raw"), al_sym("i64")),
        sexp(al_sym("res_id"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("umode"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("umode_raw"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("base"), int64_t{0}),
            sexp(al_sym("<="), al_sym("blen"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("blen"), int64_t{1073741824}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("umode"), int64_t{0}),
              sexp(al_sym("!="), al_sym("umode"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_lib_eb_mark_used"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_get_tc"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("pg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_pagesz")),
              sexp(al_sym("pm"), al_sym("i64"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
              sexp(al_sym("va_chg"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("foot_hi"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("umode"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("res_id"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("base"), al_sym("pm")), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-6})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("blen"), sexp(al_sym("-"), int64_t{-1}, al_sym("pm"))),
                  sexp(al_sym("ret"), int64_t{-5})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("va_chg"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("+"), al_sym("blen"), al_sym("pm")),
                    sexp(al_sym("xor"), al_sym("pm"), int64_t{-1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("va_chg"), sexp(al_sym("-"), int64_t{-1}, al_sym("base"))),
                  sexp(al_sym("ret"), int64_t{-5})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("foot_hi"),
                  sexp(al_sym("+"), al_sym("base"), al_sym("va_chg"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("res_id"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("blen"), sexp(al_sym("-"), int64_t{-1}, al_sym("base"))),
                  sexp(al_sym("ret"), int64_t{-5})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("foot_hi"),
                  sexp(al_sym("+"), al_sym("base"), al_sym("blen"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg")),
                sexp(
                  al_sym("sidx"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_lib_eb_prep_slot", al_sym("tc"), al_sym("reg"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sidx"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("sidx"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tc_oid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("ridx"), al_sym("i64"), int64_t{-1})
                ),
                sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("umode"), int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rptr"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("reg")),
                          int64_t{56}
                        )
                      ),
                      sexp(
                        al_sym("rlen"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("reg")),
                          int64_t{64}
                        )
                      ),
                      sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("ri"), al_sym("rlen")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("re"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("ri"), int64_t{4}))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{0}),
                            al_sym("res_id")
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("re"), int64_t{8}),
                                al_sym("va_chg")
                              ),
                              sexp(al_sym("set!"), al_sym("ridx"), al_sym("ri"))
                            ),
                            sexp(al_sym("break"))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("ridx"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                        sexp(al_sym("ret"), int64_t{-1})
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
                      "rt_lib_eb_check_overlap",
                      al_sym("reg"),
                      al_sym("tc_oid"),
                      al_sym("base"),
                      al_sym("foot_hi"),
                      al_sym("umode")
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                    sexp(al_sym("ret"), int64_t{-7})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("umode"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("call"),
                        "rt_lib_eb_ensure_f_cap",
                        al_sym("reg"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("reg")),
                              int64_t{96}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("reg")),
                              int64_t{64}
                            )
                          ),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                      sexp(al_sym("ret"), int64_t{-3})
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("gen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("reg")),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("gen"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("gen"), int64_t{281474976710655LL})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                      sexp(al_sym("ret"), int64_t{-9})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("reg")),
                    int64_t{32},
                    sexp(al_sym("+"), al_sym("gen"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("umode"), int64_t{1}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("rptr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("reg")),
                            int64_t{56}
                          )
                        ),
                        sexp(
                          al_sym("last"),
                          al_sym("i64"),
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("reg")),
                              int64_t{64}
                            ),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("ridx"), al_sym("last")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("re"),
                              al_sym("ptr"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("ridx"), int64_t{4}))
                              )
                            ),
                            sexp(
                              al_sym("le"),
                              al_sym("ptr"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("+"), al_sym("rptr"), sexp(al_sym("shl"), al_sym("last"), int64_t{4}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("re"),
                            int64_t{0},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{0})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("re"),
                            int64_t{8},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("le"), int64_t{8})
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("reg")),
                        int64_t{64},
                        al_sym("last")
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("flen"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("reg")),
                          int64_t{96}
                        )
                      ),
                      sexp(
                        al_sym("fe"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("reg")),
                              int64_t{88}
                            ),
                            sexp(al_sym("*"), al_sym("flen"), int64_t{48})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{0}, al_sym("tc_oid")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{8}, al_sym("sidx")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{16}, al_sym("base")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{24}, al_sym("foot_hi")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{32}, al_sym("va_chg")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{40}, al_sym("umode")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("reg")),
                      int64_t{96},
                      sexp(al_sym("+"), al_sym("flen"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sl"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                              int64_t{0}
                            ),
                            sexp(al_sym("shl"), al_sym("sidx"), int64_t{6})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{8}, al_sym("base")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{16}, al_sym("blen")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{24}, int64_t{1}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{32}, al_sym("owner_tag")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{40}, al_sym("umode")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{48}, al_sym("va_chg")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{56}, int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("sl"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                        int64_t{0}
                      ),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{12}), al_sym("sidx"))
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

/// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_revoke() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_eb_f_update",
      sexp(
        sexp(al_sym("reg"), al_sym("i64")),
        sexp(al_sym("tc_oid"), al_sym("i64")),
        sexp(al_sym("sidx"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("new_st"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("call-void"), "rt_lib_eb_lock", al_sym("reg")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("reg"))),
          sexp(
            al_sym("fptr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{88})
          ),
          sexp(
            al_sym("flen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{96})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("flen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fe"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("fptr"), sexp(al_sym("*"), al_sym("i"), int64_t{48}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{0}),
                  al_sym("tc_oid")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{8}),
                  al_sym("sidx")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("fe"),
                    int64_t{40},
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{40}),
                        int64_t{3}
                      ),
                      sexp(al_sym("shl"), al_sym("new_st"), int64_t{2})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{1}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("vc"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{32})
                        ),
                        sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("flen"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("rp"),
                        int64_t{48},
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{48}),
                          al_sym("vc")
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("last")),
                        sexp(
                          al_sym("memcpy"),
                          al_sym("fe"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("fptr"), sexp(al_sym("*"), al_sym("last"), int64_t{48}))
                          ),
                          int64_t{48}
                        )
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{96}, al_sym("last"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{0}, int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("fe"), int64_t{8}, int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("fe"),
                        int64_t{40},
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("fe"), int64_t{40}),
                            int64_t{3}
                          ),
                          int64_t{12}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("call-void"), "rt_lib_eb_unlock", al_sym("reg")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_eb_revoke_slot",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("sidx"), al_sym("i64")),
        sexp(al_sym("force_p"), al_sym("i64")),
        sexp(al_sym("quar_p"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tptr"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sl_a"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
          ),
          sexp(
            al_sym("sg"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sl_a")),
              int64_t{0}
            )
          ),
          sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("and"), al_sym("sg"), int64_t{255})),
          sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sg"), int64_t{8})),
          sexp(
            al_sym("tc_oid"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73728})),
              int64_t{0}
            )
          ),
          sexp(al_sym("reg"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_reg"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("force_p"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sl_a")),
                    int64_t{24}
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{-11})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sl_a")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{2})
            ),
            sexp(
              al_sym("call-void"),
              "rt_lib_eb_f_update",
              al_sym("reg"),
              al_sym("tc_oid"),
              al_sym("sidx"),
              int64_t{0},
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("st"), int64_t{3}),
            sexp(al_sym("ret"), int64_t{-12})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bptr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sl_a")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("mlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sl_a")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("umode"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sl_a")),
                int64_t{40}
              )
            ),
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("umode"), int64_t{1}),
                sexp(al_sym("call"), "rt_pal_munmap_raw", al_sym("bptr"), al_sym("mlen")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_lib_eb_f_update",
                al_sym("reg"),
                al_sym("tc_oid"),
                al_sym("sidx"),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("sl"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sl_a")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sl"),
                  int64_t{0},
                  sexp(al_sym("shl"), al_sym("gen"), int64_t{8})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{8}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{16}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{32}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{40}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{48}, int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                int64_t{0},
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                    int64_t{0}
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("quar_p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_lib_eb_f_update",
                al_sym("reg"),
                al_sym("tc_oid"),
                al_sym("sidx"),
                int64_t{2},
                int64_t{3}
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("sl"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sl_a")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sl"),
                  int64_t{0},
                  sexp(al_sym("shl"), al_sym("gen"), int64_t{8})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{8}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{16}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{32}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{40}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sl"), int64_t{48}, int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                int64_t{0},
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73752})),
                    int64_t{0}
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("ret"), int64_t{-13})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sl_a")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{3})
          ),
          sexp(
            al_sym("call-void"),
            "rt_lib_eb_f_update",
            al_sym("reg"),
            al_sym("tc_oid"),
            al_sym("sidx"),
            int64_t{0},
            int64_t{2}
          ),
          sexp(al_sym("ret"), int64_t{-13})
        )
      )
    )
  );
}

/// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ext_bytes_revoke_api() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_pin",
      sexp(sexp(al_sym("tok"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_peek_tc"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("<="), al_sym("tok"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-12})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{4095})),
            sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{12})),
            sexp(
              al_sym("tptr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tcap"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap"))
            ),
            sexp(al_sym("ret"), int64_t{-12})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sl"),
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
                sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{0}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pc"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pc"), int64_t{-1}),
                sexp(al_sym("ret"), int64_t{-5})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("sl"),
                int64_t{24},
                sexp(al_sym("+"), al_sym("pc"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_unpin",
      sexp(sexp(al_sym("tok"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_peek_tc"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("<="), al_sym("tok"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-12})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{4095})),
            sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{12})),
            sexp(
              al_sym("tptr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tcap"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap"))
            ),
            sexp(al_sym("ret"), int64_t{-12})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sl"),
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
                sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{0}),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{8}), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pc"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-5})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("sl"),
                int64_t{24},
                sexp(al_sym("-"), al_sym("pc"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_revoke",
      sexp(sexp(al_sym("tok"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_peek_tc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("tc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-12})
        ),
        sexp(
          al_sym("if"),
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
          sexp(al_sym("ret"), int64_t{-10})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("tok"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-12})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{4095})),
            sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{12})),
            sexp(
              al_sym("tptr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tcap"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("sidx"), al_sym("tcap"))
            ),
            sexp(al_sym("ret"), int64_t{-12})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sg"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{6}))
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("st"), al_sym("i64"), sexp(al_sym("and"), al_sym("sg"), int64_t{255}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("sg"), int64_t{8}), al_sym("gen")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("st"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("st"), int64_t{3})
                )
              ),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_lib_eb_revoke_slot",
              al_sym("tc"),
              al_sym("sidx"),
              int64_t{0},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_force_revoke_tag",
      sexp(sexp(al_sym("owner_tag"), al_sym("i64")), sexp(al_sym("flags_raw"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("flags_raw"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("flags"), int64_t{0}),
            sexp(al_sym("!="), al_sym("flags"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_peek_tc"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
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
            sexp(al_sym("ret"), int64_t{-10})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("tcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
                  int64_t{0}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("tcap")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sl"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
                    )
                  ),
                  sexp(
                    al_sym("st"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{0}),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                      sexp(al_sym("=="), al_sym("st"), int64_t{3})
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{32}),
                      al_sym("owner_tag")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("call"),
                        "rt_lib_eb_revoke_slot",
                        al_sym("tc"),
                        al_sym("i"),
                        int64_t{1},
                        al_sym("flags")
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{-13})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_ext_bytes_force_revoke_thread",
      sexp(sexp(al_sym("flags_raw"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("flags_raw"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("flags"), int64_t{0}),
            sexp(al_sym("!="), al_sym("flags"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("call"), "rt_lib_eb_peek_tc"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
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
            sexp(al_sym("ret"), int64_t{-10})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73736})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("tcap"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73744})),
                  int64_t{0}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tptr"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("tcap")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sl"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("tptr"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
                    )
                  ),
                  sexp(
                    al_sym("st"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sl"), int64_t{0}),
                      int64_t{255}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                    sexp(al_sym("=="), al_sym("st"), int64_t{3})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("call"),
                        "rt_lib_eb_revoke_slot",
                        al_sym("tc"),
                        al_sym("i"),
                        int64_t{1},
                        al_sym("flags")
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{-13})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    )
  );
}

/// No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_cstr_len_byte() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_len",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("p"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("aligned"), al_sym("i64"), sexp(al_sym("and"), al_sym("p"), int64_t{-16})),
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("and"), al_sym("p"), int64_t{15})),
              sexp(
                al_sym("vz"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{0})
              ),
              sexp(
                al_sym("m0"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("i64->ptr"), al_sym("aligned")),
                        int64_t{0}
                      ),
                      al_sym("vz")
                    )
                  ),
                  al_sym("off")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("ctz"), al_sym("m0")))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), int64_t{16}, al_sym("off"))),
                sexp(
                  al_sym("m1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("i64->ptr"), al_sym("aligned")),
                        int64_t{16}
                      ),
                      al_sym("vz")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("n"), sexp(al_sym("ctz"), al_sym("m1"))))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("+"), al_sym("aligned"), int64_t{32}))),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{16})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("q"), int64_t{16}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("m2"),
                          al_sym("i64"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                sexp(al_sym("i64->ptr"), al_sym("q")),
                                int64_t{0}
                              ),
                              al_sym("vz")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("m2"), int64_t{0}),
                        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("n"), sexp(al_sym("ctz"), al_sym("m2"))))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("n"), int64_t{16777216}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(al_sym("i64->ptr"), al_sym("q")),
                            int64_t{0}
                          ),
                          al_sym("vz")
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(al_sym("i64->ptr"), al_sym("q")),
                            int64_t{16}
                          ),
                          al_sym("vz")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("v0"), al_sym("v1"))),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("v0"))),
                          sexp(
                            al_sym("res"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("ma"), int64_t{0}),
                              sexp(al_sym("+"), al_sym("n"), sexp(al_sym("ctz"), al_sym("ma"))),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("+"), al_sym("n"), int64_t{16}),
                                sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("v1")))
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("res"), int64_t{16777216}),
                            al_sym("res"),
                            int64_t{-1}
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{32}))
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("n"), int64_t{16777216}),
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
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("n"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), al_sym("n"))
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_byte_raw",
      sexp(
        sexp(al_sym("sp"), al_sym("ptr")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("vt"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                ),
                sexp(
                  al_sym("m0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("vmask"),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pos")
                      ),
                      al_sym("vt")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0"))),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("pos")
                        ),
                        al_sym("vt")
                      )
                    ),
                    sexp(
                      al_sym("v1"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          sexp(al_sym("+"), al_sym("pos"), int64_t{16})
                        ),
                        al_sym("vt")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("v0"), al_sym("v1"))),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("v0")))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("ma"), int64_t{0}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("ma"))),
                              int64_t{3}
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("+"), al_sym("pos"), int64_t{16}),
                                sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("v1")))
                              ),
                              int64_t{3}
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("sp"),
                            al_sym("pos")
                          ),
                          al_sym("vt")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m1"))),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("tpos"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                    sexp(
                      al_sym("mt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("tpos")
                            ),
                            al_sym("vt")
                          )
                        ),
                        sexp(al_sym("-"), al_sym("pos"), al_sym("tpos"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("mt"))),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{16}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tpos"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                sexp(
                  al_sym("vt"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                ),
                sexp(
                  al_sym("mt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("vmask"),
                      sexp(
                        al_sym("veq"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("tpos")
                        ),
                        al_sym("vt")
                      )
                    ),
                    sexp(al_sym("-"), al_sym("pos"), al_sym("tpos"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("mt"))),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                ),
                al_sym("target")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                ),
                al_sym("target")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        )
      )
    )
  );
}

/// No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_cstr_find() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_multi",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("hlen"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("nlen"), al_sym("i64")),
        sexp(al_sym("si"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), al_sym("nlen")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("si"), al_sym("lim")),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1})),
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
              )
            ),
            sexp(
              al_sym("cl"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("np"),
                  sexp(al_sym("-"), al_sym("nlen"), int64_t{1})
                )
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("si"), int64_t{15}), al_sym("lim")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("vc0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("c0"))
                    ),
                    sexp(
                      al_sym("vcl"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("cl"))
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("si"), int64_t{15}), al_sym("lim")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("m"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("hp"),
                                  al_sym("si")
                                ),
                                al_sym("vc0")
                              )
                            ),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("veq"),
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("hp"),
                                  sexp(al_sym("+"), al_sym("si"), al_sym("last"))
                                ),
                                al_sym("vcl")
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("cand"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("si"), sexp(al_sym("ctz"), al_sym("m")))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cand"), int64_t{3}))
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
                              sexp(al_sym("k"), al_sym("i64"), int64_t{1})
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("last")),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("!="),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    al_sym("hp"),
                                    sexp(al_sym("+"), al_sym("cand"), al_sym("k"))
                                  ),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("np"), al_sym("k"))
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                                  sexp(al_sym("break"))
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym("<"), al_sym("k"), al_sym("last")),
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
                                        al_sym("hp"),
                                        sexp(al_sym("+"), al_sym("cand"), al_sym("k"))
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("k"))
                                    )
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                                    sexp(al_sym("break"))
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cand"), int64_t{3}))
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("m"),
                          sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{16}))
                  )
                )
              )
            ),
            sexp(al_sym("portable"), sexp(al_sym("progn")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), al_sym("si"), al_sym("lim")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("hp"), al_sym("si"))
                  ),
                  al_sym("c0")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("hp"),
                      sexp(al_sym("+"), al_sym("si"), al_sym("last"))
                    )
                  ),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("last")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hp"),
                          sexp(al_sym("+"), al_sym("si"), al_sym("k"))
                        ),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("np"), al_sym("k"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("last")),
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
                              al_sym("hp"),
                              sexp(al_sym("+"), al_sym("si"), al_sym("k"))
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("k"))
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find",
      sexp(
        sexp(al_sym("hay"), al_sym("val")),
        sexp(al_sym("needle"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hay"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("needle"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("xor"), al_sym("wh"), int64_t{2}),
                  sexp(al_sym("xor"), al_sym("wn"), int64_t{2})
                ),
                al_sym("ws")
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{6})
            ),
            sexp(
              al_sym("nlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{6})
            ),
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("si"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("si"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nlen"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("si"), al_sym("hlen")),
                sexp(al_sym("i64->val"), int64_t{-8}),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{-2})
              ),
              sexp(
                al_sym("nh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{-2})
              ),
              sexp(
                al_sym("hp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("hh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("wh"), int64_t{14})
                  )
                )
              ),
              sexp(
                al_sym("np"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("nh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("wn"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nlen"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("si"), al_sym("hlen")),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_lib_cstr_find_byte_raw",
                  al_sym("hp"),
                  al_sym("si"),
                  al_sym("hlen"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_lib_cstr_find_multi",
              al_sym("hp"),
              al_sym("hlen"),
              al_sym("np"),
              al_sym("nlen"),
              al_sym("si")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_eq_at",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("sub"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wsub"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sub"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                  sexp(al_sym("xor"), al_sym("wsub"), int64_t{2})
                ),
                al_sym("wi")
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("wsub")),
                int64_t{6}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("slen"), al_sym("n")),
              sexp(al_sym("u>"), al_sym("i"), sexp(al_sym("-"), al_sym("slen"), al_sym("n")))
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tv"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("bh"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wsub")),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("a"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                      sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                    ),
                    al_sym("i")
                  )
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("bh"), int64_t{0}),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wsub")),
                      int64_t{14}
                    ),
                    sexp(al_sym("+"), al_sym("wsub"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("n"), int64_t{16}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{8}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0}),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{0})
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("a"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{8})
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("b"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{8})
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      al_sym("tv"),
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{4}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("a"), int64_t{0})
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("b"), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                al_sym("a"),
                                sexp(al_sym("-"), al_sym("n"), int64_t{4})
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i32"),
                                al_sym("b"),
                                sexp(al_sym("-"), al_sym("n"), int64_t{4})
                              )
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      al_sym("tv"),
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{2}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i16"), al_sym("a"), int64_t{0})
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i16"), al_sym("b"), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i16"),
                                al_sym("a"),
                                sexp(al_sym("-"), al_sym("n"), int64_t{2})
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i16"),
                                al_sym("b"),
                                sexp(al_sym("-"), al_sym("n"), int64_t{2})
                              )
                            )
                          )
                        ),
                        int64_t{0}
                      ),
                      al_sym("tv"),
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("n"), int64_t{1}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("a"), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("b"), int64_t{0})
                        )
                      ),
                      al_sym("tv"),
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("tv"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{16}), al_sym("n")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("veq"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("a"),
                              al_sym("k")
                            ),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("b"),
                              al_sym("k")
                            )
                          )
                        ),
                        int64_t{65535}
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("a"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{16})
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("b"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{16})
                          )
                        )
                      ),
                      int64_t{65535}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(al_sym("ret"), al_sym("tv"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("n")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("k")),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("k"))
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("a"), al_sym("k"))
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("b"), al_sym("k"))
                        )
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  ),
                  sexp(al_sym("ret"), al_sym("tv"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_cstr_scan() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_byte",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("byte_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("byte_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                sexp(al_sym("or"), al_sym("wstart"), al_sym("wb"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_lib_cstr_find_byte_raw",
              al_sym("sp"),
              al_sym("pos"),
              al_sym("slen"),
              sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}), int64_t{255})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_byte_in",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end"))),
          sexp(al_sym("wch"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ch")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), sexp(al_sym("xor"), al_sym("ws"), int64_t{2}), al_sym("a")),
                sexp(al_sym("or"), al_sym("b"), al_sym("wch"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("hi"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
            sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("lo"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
            sexp(al_sym("set!"), al_sym("lo"), al_sym("hi"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_lib_cstr_find_byte_raw",
              al_sym("sp"),
              al_sym("lo"),
              al_sym("hi"),
              sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wch"), int64_t{3}), int64_t{255})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_skip_ws",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), sexp(al_sym("xor"), al_sym("ws"), int64_t{2}), al_sym("wstart")),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("c"), int64_t{32}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("c"), int64_t{9}),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("c"), int64_t{10}),
                        sexp(al_sym("!="), al_sym("c"), int64_t{13})
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("slen"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_json_special",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                sexp(al_sym("or"), al_sym("a"), al_sym("b"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("hi"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
            sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("lo"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
            sexp(al_sym("set!"), al_sym("lo"), al_sym("hi"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("v32"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                      ),
                      sexp(
                        al_sym("vq"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("vs"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("w"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("lo")
                            )
                          ),
                          sexp(
                            al_sym("m"),
                            al_sym("i64"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("vor"),
                                sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                                sexp(
                                  al_sym("vor"),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("vq")),
                                  sexp(al_sym("veq"), al_sym("w"), al_sym("vs"))
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("m"))),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{16}))
                    )
                  )
                )
              ),
              sexp(al_sym("portable"), sexp(al_sym("progn")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("lo"), al_sym("hi")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("lo"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("c"), int64_t{32}),
                    sexp(al_sym(">="), al_sym("c"), int64_t{128}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{92})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_cstr_find_html_special",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), sexp(al_sym("xor"), al_sym("ws"), int64_t{2}), al_sym("wstart")),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{15}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("pos"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sh"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-2})
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{14}),
                    sexp(al_sym("+"), al_sym("ws"), int64_t{14})
                  )
                )
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("k34"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("k1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{1})
                      ),
                      sexp(
                        al_sym("k39"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{39})
                      ),
                      sexp(
                        al_sym("k2"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{2})
                      ),
                      sexp(
                        al_sym("k62"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{62})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("v"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("sp"),
                              al_sym("pos")
                            )
                          ),
                          sexp(
                            al_sym("m"),
                            al_sym("i64"),
                            sexp(
                              al_sym("vmask"),
                              sexp(
                                al_sym("vor"),
                                sexp(al_sym("veq"), al_sym("v"), al_sym("k34")),
                                sexp(
                                  al_sym("vor"),
                                  sexp(al_sym("veq"), sexp(al_sym("vor"), al_sym("v"), al_sym("k1")), al_sym("k39")),
                                  sexp(al_sym("veq"), sexp(al_sym("vor"), al_sym("v"), al_sym("k2")), al_sym("k62"))
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                                int64_t{3}
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                    )
                  )
                )
              ),
              sexp(al_sym("portable"), sexp(al_sym("progn")))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                    sexp(al_sym("=="), sexp(al_sym("or"), al_sym("c"), int64_t{1}), int64_t{39}),
                    sexp(al_sym("=="), sexp(al_sym("or"), al_sym("c"), int64_t{2}), int64_t{62})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          )
        )
      )
    )
  );
}

/// Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error).
[[nodiscard]] AlVal xa_air_rt_pal_lib_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_lib_shutdown_and_error();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_lib_cstr_scan(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_lib_cstr_find(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_lib_cstr_len_byte(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke_api(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_pal_ext_bytes_reg(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_pal_ext_bytes_va_rel(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_pal_ext_bytes_va(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_pal_ext_bytes_core(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_pal_ffi_handles_ctl(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_pal_ffi_handles_rw(), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_append_fast(xa_air_rt_pal_lib_stop_threads(), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_append_fast(xa_air_rt_pal_lib_stop_pool(), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_append_fast(xa_air_rt_pal_lib_reap_and_free(), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_append_fast(xa_air_rt_pal_lib_wake_and_evict(), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_append_fast(xa_air_rt_pal_lib_detach_and_stop_check(), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_append_fast(xa_air_rt_pal_lib_init_and_attach(), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_append_fast(xa_air_rt_pal_lib_init_and_rollback(), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_append_fast(xa_air_rt_pal_lib_thread_contexts(), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_append_fast(xa_air_rt_pal_lib_messages_and_actors(), _x_th_20);
  return xa_append_fast(xa_air_rt_pal_lib_lifecycle_state(), _x_th_21);
}

/// Provide fd I/O and normalize path and fd stat results.
// local
[[nodiscard]] AlVal xa_air_rt_pal_fs_file_io() {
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
            al_sym("os_fl"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_pal_map_open_flags", al_sym("pal_flags"))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "open",
                        int64_t{2},
                        al_sym("path"),
                        al_sym("os_fl"),
                        al_sym("mode")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), al_sym("fd"))
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("sys"),
                al_sym("openat"),
                int64_t{-100},
                al_sym("path"),
                al_sym("os_fl"),
                al_sym("mode")
              )
            )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "close", int64_t{0}, al_sym("fd"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("close"), al_sym("fd")))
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "read",
                  int64_t{0},
                  al_sym("fd"),
                  al_sym("buf"),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("buf"), al_sym("n"))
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "write",
                  int64_t{0},
                  al_sym("fd"),
                  al_sym("buf"),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("write"), al_sym("fd"), al_sym("buf"), al_sym("n"))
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{160}))
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nofollow"), int64_t{0}),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "lstat", int64_t{0}, al_sym("path"), al_sym("sb_i"))
                    )
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "stat", int64_t{0}, al_sym("path"), al_sym("sb_i"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("sbp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sb_i"))),
                sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i"))),
                sexp(
                  al_sym("sdev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("sbp"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{0},
                sexp(
                  al_sym("zext"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("sbp"), int64_t{4})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{96})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{48})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{56})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{40},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sdev"), int64_t{24}), int64_t{255}),
                    int64_t{32}
                  ),
                  sexp(al_sym("and"), al_sym("sdev"), int64_t{16777215})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_stat_path",
                  al_sym("path"),
                  al_sym("nofollow"),
                  al_sym("tmp")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i")))),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("out"), int64_t{24}, int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{24})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{40},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{32})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{160}))
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "fstat", int64_t{0}, al_sym("fd"), al_sym("sb_i"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("sbp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sb_i"))),
                sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i"))),
                sexp(
                  al_sym("sdev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("sbp"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{0},
                sexp(
                  al_sym("zext"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("sbp"), int64_t{4})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{96})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{48})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{56})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sbp"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{40},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sdev"), int64_t{24}), int64_t{255}),
                    int64_t{32}
                  ),
                  sexp(al_sym("and"), al_sym("sdev"), int64_t{16777215})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("tmp"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_i")))),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("out"), int64_t{24}, int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{24})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{40},
                sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{32})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// Wrap path operations and descriptor flag changes in the PAL ABI.
// local
[[nodiscard]] AlVal xa_air_rt_pal_fs_paths_and_flags() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_mkdir",
      sexp(sexp(al_sym("path"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "mkdir", int64_t{0}, al_sym("path"), al_sym("mode"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("mkdirat"), int64_t{-100}, al_sym("path"), al_sym("mode"))
          )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "unlink", int64_t{0}, al_sym("path"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("unlinkat"), int64_t{-100}, al_sym("path"), int64_t{0})
          )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "rename", int64_t{0}, al_sym("src"), al_sym("dst"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("renameat"),
              int64_t{-100},
              al_sym("src"),
              int64_t{-100},
              al_sym("dst")
            )
          )
        )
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
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "readlink",
                  int64_t{0},
                  al_sym("path"),
                  al_sym("buf"),
                  al_sym("buflen")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("readlinkat"),
              int64_t{-100},
              al_sym("path"),
              al_sym("buf"),
              al_sym("buflen")
            )
          )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "getcwd", int64_t{0}, al_sym("buf"), al_sym("buflen"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("p"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("n"), al_sym("buflen")),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
                        int64_t{0}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              ),
              sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("getcwd"), al_sym("buf"), al_sym("buflen"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_chmod",
      sexp(sexp(al_sym("path"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "chmod", int64_t{0}, al_sym("path"), al_sym("mode"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("fchmodat"),
              int64_t{-100},
              al_sym("path"),
              al_sym("mode"),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_fcntl_nonblock",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("on"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fl"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "fcntl", int64_t{2}, al_sym("fd"), int64_t{3})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fl"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nfl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("on"), int64_t{0}),
                    sexp(al_sym("or"), al_sym("fl"), int64_t{4}),
                    sexp(al_sym("and"), al_sym("fl"), int64_t{-5})
                  )
                ),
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
                        "fcntl",
                        int64_t{2},
                        al_sym("fd"),
                        int64_t{4},
                        al_sym("nfl")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fl"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{3}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fl"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("fl"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nfl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("on"), int64_t{0}),
                    sexp(al_sym("or"), al_sym("fl"), int64_t{2048}),
                    sexp(al_sym("and"), al_sym("fl"), int64_t{-2049})
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{4}, al_sym("nfl"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_fcntl_cloexec",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "fcntl", int64_t{2}, al_sym("fd"), int64_t{2}, int64_t{1})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{2}, int64_t{1})
          )
        )
      )
    )
  );
}

/// Provide clocks, RNG, exit, pipes, and executable path lookup.
// local
[[nodiscard]] AlVal xa_air_rt_pal_fs_process_basics() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_clock_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ts_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "clock_gettime", int64_t{0}, int64_t{6}, al_sym("ts_i"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0}),
                    int64_t{1000000000}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
              sexp(
                al_sym("_rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("clock_gettime"),
                  int64_t{1},
                  sexp(al_sym("ptr->i64"), al_sym("ts"))
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0}),
                  int64_t{1000000000}
                ),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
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
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ts_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))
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
          sexp(al_sym("srem"), al_sym("ns"), int64_t{1000000000})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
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
                      sexp(al_sym("call-ext-raw"), "nanosleep", int64_t{0}, al_sym("ts_i"), int64_t{0})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("ret"),
              sexp(al_sym("sys"), al_sym("nanosleep"), al_sym("ts_i"), int64_t{0})
            )
          )
        )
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
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("call-ext-raw-void"),
            "arc4random_buf",
            int64_t{0},
            al_sym("buf"),
            al_sym("n")
          ),
          sexp(al_sym("ret"), al_sym("n"))
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("getrandom"), al_sym("buf"), al_sym("n"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_exit",
      sexp(sexp(al_sym("code"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(al_sym("call-ext-raw-void"), "_exit", int64_t{0}, al_sym("code"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("sys-void"), al_sym("exit_group"), al_sym("code")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_pipe",
      sexp(sexp(al_sym("fds_ptr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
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
                    sexp(al_sym("call-ext-raw"), "pipe", int64_t{0}, al_sym("fds_ptr"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("fds_ptr")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("wfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("fds_ptr")),
                      int64_t{4}
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_pal_fcntl_cloexec", al_sym("rfd")),
              sexp(al_sym("call-void"), "rt_pal_fcntl_cloexec", al_sym("wfd")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("pipe2"), al_sym("fds_ptr"), int64_t{524288})
          )
        )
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
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sz_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("sz_i")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("buflen"))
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
                        "_NSGetExecutablePath",
                        int64_t{0},
                        al_sym("buf"),
                        al_sym("sz_i")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{-34})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("n"), al_sym("buflen")),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
                          int64_t{0}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                ),
                sexp(al_sym("ret"), al_sym("n"))
              )
            )
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    )
  );
}

/// Enumerate directory entries through the native filesystem ABI.
// local
[[nodiscard]] AlVal xa_air_rt_pal_fs_directory_list() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_dir_list",
      sexp(sexp(al_sym("path_cstr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dirp"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "opendir", int64_t{0}, al_sym("path_cstr"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("dirp"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("buf"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    int64_t{65536},
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("cap"), al_sym("i64"), int64_t{65536}),
                sexp(al_sym("used"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("oom"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ent"),
                      al_sym("i64"),
                      sexp(al_sym("call-ext-raw"), "readdir", int64_t{0}, al_sym("dirp"))
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ent"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("namlen"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), al_sym("ent")),
                            int64_t{18}
                          )
                        )
                      ),
                      sexp(al_sym("name_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ent"), int64_t{21})),
                      sexp(al_sym("skip"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("namlen"), int64_t{1}),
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
                              sexp(al_sym("i64->ptr"), al_sym("name_p")),
                              int64_t{0}
                            )
                          ),
                          int64_t{46}
                        ),
                        sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("namlen"), int64_t{2}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("name_p")),
                                int64_t{0}
                              )
                            ),
                            int64_t{46}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("name_p")),
                                int64_t{1}
                              )
                            ),
                            int64_t{46}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("skip"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("u>"),
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("used"), al_sym("namlen")), int64_t{2}),
                            al_sym("cap")
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("nb"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("sys"),
                                  al_sym("mmap"),
                                  int64_t{0},
                                  sexp(al_sym("shl"), al_sym("cap"), int64_t{1}),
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
                                sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                                sexp(al_sym("u>"), al_sym("nb"), int64_t{-4096})
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("oom"), int64_t{1}),
                                sexp(al_sym("break"))
                              )
                            ),
                            sexp(
                              al_sym("memcpy"),
                              sexp(al_sym("i64->ptr"), al_sym("nb")),
                              sexp(al_sym("i64->ptr"), al_sym("buf")),
                              al_sym("used")
                            ),
                            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                            sexp(al_sym("set!"), al_sym("buf"), al_sym("nb")),
                            sexp(al_sym("set!"), al_sym("cap"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i16"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("used"))),
                          int64_t{0},
                          sexp(al_sym("trunc"), al_sym("i16"), al_sym("namlen"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("namlen"), int64_t{0}),
                          sexp(
                            al_sym("memcpy"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("buf"), al_sym("used")), int64_t{2})
                            ),
                            sexp(al_sym("i64->ptr"), al_sym("name_p")),
                            al_sym("namlen")
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("used"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("used"), al_sym("namlen")), int64_t{2})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-ext-raw-void"), "closedir", int64_t{0}, al_sym("dirp")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("oom"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
                  sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
                  int64_t{0},
                  al_sym("buf")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
                  int64_t{0},
                  al_sym("cap")
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("off"), al_sym("used")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("nl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("off"))),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("nl"))),
                      sexp(
                        al_sym("dst"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("dst")),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("buf"), al_sym("off")), int64_t{2})
                        ),
                        al_sym("nl")
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("acc"))
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("off"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("off"), al_sym("nl")), int64_t{2})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                sexp(al_sym("ret"), al_sym("acc"))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    )
  );
}

/// Provide process spawning and PATH-based executable lookup.
// local
[[nodiscard]] AlVal xa_air_rt_pal_fs_spawn() {
  return sexp(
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
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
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
                      "posix_spawn",
                      int64_t{0},
                      al_sym("pid_out"),
                      al_sym("path"),
                      al_sym("file_actions"),
                      al_sym("attrp"),
                      al_sym("argv"),
                      al_sym("envp")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc")))
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_spawn_exec",
      sexp(
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("envp"), al_sym("i64")),
        sexp(al_sym("in_fd"), al_sym("i64")),
        sexp(al_sym("out_fd"), al_sym("i64")),
        sexp(al_sym("err_fd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("attr_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("fa_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("sigset_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("pid_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("rc1"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "posix_spawnattr_init", int64_t{0}, al_sym("attr_i"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc1"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc1"))
                )
              )
            ),
            sexp(
              al_sym("call-ext-raw-void"),
              "posix_spawnattr_setflags",
              int64_t{0},
              al_sym("attr_i"),
              int64_t{16388}
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("sigset_i")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{16781312})
            ),
            sexp(
              al_sym("call-ext-raw-void"),
              "posix_spawnattr_setsigdefault",
              int64_t{0},
              al_sym("attr_i"),
              al_sym("sigset_i")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "posix_spawn_file_actions_init",
                        int64_t{0},
                        al_sym("fa_i")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc2"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-ext-raw-void"),
                    "posix_spawnattr_destroy",
                    int64_t{0},
                    al_sym("attr_i")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc2"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("in_fd"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("in_fd"), int64_t{0})
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_adddup2",
                  int64_t{0},
                  al_sym("fa_i"),
                  al_sym("in_fd"),
                  int64_t{0}
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_addinherit_np",
                  int64_t{0},
                  al_sym("fa_i"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("out_fd"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("out_fd"), int64_t{1})
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_adddup2",
                  int64_t{0},
                  al_sym("fa_i"),
                  al_sym("out_fd"),
                  int64_t{1}
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_addinherit_np",
                  int64_t{0},
                  al_sym("fa_i"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("err_fd"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("err_fd"), int64_t{2})
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_adddup2",
                  int64_t{0},
                  al_sym("fa_i"),
                  al_sym("err_fd"),
                  int64_t{2}
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_addinherit_np",
                  int64_t{0},
                  al_sym("fa_i"),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("pid_i")),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc3"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "posix_spawn",
                          int64_t{0},
                          al_sym("pid_i"),
                          al_sym("path"),
                          al_sym("fa_i"),
                          al_sym("attr_i"),
                          al_sym("argv"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("envp"), int64_t{0}),
                            al_sym("envp"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("call-ext-raw"), "_NSGetEnviron", int64_t{0})),
                              int64_t{0}
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawn_file_actions_destroy",
                  int64_t{0},
                  al_sym("fa_i")
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "posix_spawnattr_destroy",
                  int64_t{0},
                  al_sym("attr_i")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc3"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc3"))
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("pid_i")),
                      int64_t{0}
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_spawn_exec_search",
      sexp(
        sexp(al_sym("cmd"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("envp"), al_sym("i64")),
        sexp(al_sym("in_fd"), al_sym("i64")),
        sexp(al_sym("out_fd"), al_sym("i64")),
        sexp(al_sym("err_fd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("clen"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("pid"), al_sym("i64"), int64_t{-2}),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("pbuf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
              ),
              sexp(
                al_sym("st_buf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{160}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("clen"), int64_t{4096}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("cmd")),
                        al_sym("clen")
                      )
                    )
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("c"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{47}),
                  sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
                )
              ),
              sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("clen"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-2})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_pal_spawn_exec",
                al_sym("cmd"),
                al_sym("argv"),
                al_sym("envp"),
                al_sym("in_fd"),
                al_sym("out_fd"),
                al_sym("err_fd")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("clen"), int64_t{480}),
              sexp(al_sym("ret"), int64_t{-36})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), int64_t{3}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pv"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                      sexp(al_sym("data"), "rt_d_w1s_usrbin"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                        sexp(al_sym("data"), "rt_d_w1s_bin"),
                        sexp(al_sym("data"), "rt_d_w1s_usrlocbin")
                      )
                    )
                  ),
                  sexp(
                    al_sym("po"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pv")), int64_t{2})
                  ),
                  sexp(
                    al_sym("pl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("po")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("pbuf")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
                  al_sym("pl")
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pbuf"), al_sym("pl"))),
                  sexp(al_sym("i64->ptr"), al_sym("cmd")),
                  sexp(al_sym("+"), al_sym("clen"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "stat", int64_t{0}, al_sym("pbuf"), al_sym("st_buf"))
                      )
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("pid"),
                      sexp(
                        al_sym("call"),
                        "rt_pal_spawn_exec",
                        al_sym("pbuf"),
                        al_sym("argv"),
                        al_sym("envp"),
                        al_sym("in_fd"),
                        al_sym("out_fd"),
                        al_sym("err_fd")
                      )
                    ),
                    sexp(al_sym("break"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("pid"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    )
  );
}

/// Return PAL file, filesystem, time, RNG, and process routines.
[[nodiscard]] AlVal xa_air_rt_pal_fs_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_fs_spawn();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_fs_directory_list(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_fs_process_basics(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_fs_paths_and_flags(), _x_th_3);
  return xa_append_fast(xa_air_rt_pal_fs_file_io(), _x_th_4);
}

