// [Alien pure view (cpp) | 28 fns, 0 structs | 0 effectful]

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

/// Part 1 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_spin_lock .. rt_w2p_tc_lock_clr (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_spin_lock",
      sexp(sexp(al_sym("lock_ptr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lock_ptr")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("spin-hint"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_spin_unlock",
      sexp(sexp(al_sym("lock_ptr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("lock_ptr")),
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_tc_lock_set",
      sexp(sexp(al_sym("bit"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lp"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0}),
            al_sym("bit")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_tc_lock_clr",
      sexp(sexp(al_sym("bit"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lp"),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0}),
            sexp(al_sym("xor"), int64_t{-1}, al_sym("bit"))
          )
        )
      )
    )
  );
}

/// Part 2 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_perm_alloc_try .. rt_perm_alloc (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_perm_alloc_try",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nbytes"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
            sexp(al_sym("u<="), al_sym("sz"), int64_t{4096})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tp"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("te"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69944})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), al_sym("tp"), al_sym("te")),
                sexp(al_sym("u<="), al_sym("sz"), sexp(al_sym("-"), al_sym("te"), al_sym("tp")))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("tp"), al_sym("sz"))
                ),
                sexp(al_sym("ret"), al_sym("tp"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("laddr"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
                sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("laddr"))),
                sexp(
                  al_sym("tlp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("laddr"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("tlp"),
                int64_t{0},
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pp_addr"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr"))
                  ),
                  sexp(
                    al_sym("pe_addr"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end"))
                  ),
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("pp_addr"), int64_t{0})
                  ),
                  sexp(
                    al_sym("pend"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("pe_addr"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), int64_t{32768}), al_sym("pend")),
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
                          int64_t{8388608},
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
                        sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("tlp"),
                          int64_t{0},
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
                            int64_t{-2}
                          )
                        ),
                        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("impl"),
                      sexp(
                        al_sym("static"),
                        sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                        sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), int64_t{8388608})),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                      ),
                      sexp(
                        al_sym("portable"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("hp_addr"),
                              al_sym("ptr"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("m")),
                            int64_t{0},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("hp_addr"), int64_t{0})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("m")),
                            int64_t{8},
                            int64_t{8388608}
                          ),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("hp_addr"), int64_t{0}, al_sym("m"))
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("m"), int64_t{16})),
                        sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), int64_t{8388608})),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp_addr"),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p"), int64_t{32768})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("tlp"),
                  int64_t{0},
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
                    int64_t{-2}
                  )
                ),
                sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p"), al_sym("sz"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69944})),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p"), int64_t{32768})
                ),
                sexp(al_sym("ret"), al_sym("p"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(
                al_sym("sbhp"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                  sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("mlft"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
                sexp(al_sym("u>"), al_sym("sz"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nrem"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used")), al_sym("sz"))
                ),
                sexp(
                  al_sym("orig_hl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("avail"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("orig_hl"), al_sym("cur_hp")),
                    sexp(al_sym("-"), al_sym("orig_hl"), al_sym("cur_hp")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                int64_t{0},
                al_sym("nrem")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0},
                al_sym("cur_hp")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                int64_t{0},
                al_sym("cur_hp")
              ),
              sexp(
                al_sym("hl-set"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("nrem"), al_sym("avail")),
                  sexp(al_sym("+"), al_sym("cur_hp"), al_sym("nrem")),
                  al_sym("orig_hl")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("laddr"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
            sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("laddr"))),
            sexp(
              al_sym("tlp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("laddr"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("tlp"),
            int64_t{0},
            sexp(
              al_sym("or"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("pp_addr"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_ptr"))
              ),
              sexp(
                al_sym("pe_addr"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_end"))
              ),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp_addr"), int64_t{0})
              ),
              sexp(
                al_sym("pend"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pe_addr"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), al_sym("sz")), al_sym("pend")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("sz"), int64_t{16})),
                  sexp(
                    al_sym("chunk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("need"), int64_t{8388608}),
                      int64_t{8388608},
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("chunk"),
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
                    sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("tlp"),
                      int64_t{0},
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
                        int64_t{-2}
                      )
                    ),
                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("static"),
                    sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                    sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hp_addr"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_chunk_head"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("m")),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("hp_addr"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("m")),
                        int64_t{8},
                        al_sym("chunk")
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("hp_addr"), int64_t{0}, al_sym("m"))
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("m"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("pend"), sexp(al_sym("+"), al_sym("m"), al_sym("chunk"))),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pe_addr"), int64_t{0}, al_sym("pend"))
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp_addr"),
              int64_t{0},
              sexp(al_sym("+"), al_sym("p"), al_sym("sz"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("tlp"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tlp"), int64_t{0}),
                int64_t{-2}
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
            sexp(al_sym("ret"), al_sym("p"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_perm_alloc",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_perm_alloc_try", al_sym("nbytes"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("p"))
      )
    )
  );
}

/// Part 3 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_local_id .. rt_w2p_perm_alloc_sym (8 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_alloc_local_id",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ap"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_next_local_id"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{0})
              ),
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cur"), int64_t{2}),
                  int64_t{2},
                  al_sym("cur")
                )
              ),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), int64_t{1}))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("ap"),
                int64_t{0},
                al_sym("cur"),
                al_sym("nxt")
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), al_sym("base")))
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_semi_sz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("s"), int64_t{0}),
            int64_t{33554432},
            al_sym("s")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_find_range",
      sexp(
        sexp(al_sym("cur_in"), al_sym("i64")),
        sexp(al_sym("stop"), al_sym("i64")),
        sexp(al_sym("src_bytes"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("downcase_src"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("m80"), al_sym("i64"), int64_t{-9187201950435737472LL}),
          sexp(al_sym("c3f"), al_sym("i64"), int64_t{4557430888798830399LL}),
          sexp(al_sym("c25"), al_sym("i64"), int64_t{2676586395008836901LL}),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("cur_in"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(al_sym("!="), al_sym("cur"), al_sym("stop"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{16}
              ),
              al_sym("h")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nv"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                ),
                sexp(
                  al_sym("no"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nv")), int64_t{2})
                ),
                sexp(
                  al_sym("nl"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nl"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("+"), al_sym("no"), int64_t{16})),
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("slen")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("q1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src_bytes"), al_sym("k"))),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("q2"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), al_sym("k"))),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("q1"), al_sym("q2")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("downcase_src"), int64_t{0}),
                            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("q1"), al_sym("m80")), int64_t{0})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("up"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(al_sym("+"), al_sym("q1"), al_sym("c3f")),
                                    sexp(al_sym("+"), al_sym("q1"), al_sym("c25"))
                                  ),
                                  al_sym("m80")
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(al_sym("or"), al_sym("q1"), sexp(al_sym("shr"), al_sym("up"), int64_t{2})),
                                al_sym("q2")
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                                sexp(al_sym("break"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("downcase_src"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                              sexp(al_sym("break"))
                            ),
                            sexp(al_sym("break"))
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("c1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("src_bytes")),
                                al_sym("k")
                              )
                            )
                          ),
                          sexp(
                            al_sym("c2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sb")), al_sym("k"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("c1"), al_sym("c2")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("downcase_src"), int64_t{0}),
                              sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("c1"), int64_t{65}), int64_t{26}),
                              sexp(al_sym("!="), sexp(al_sym("+"), al_sym("c1"), int64_t{32}), al_sym("c2"))
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                              sexp(al_sym("break"))
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{3}))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{24}
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_find_bucket",
      sexp(
        sexp(al_sym("bkt"), al_sym("i64")),
        sexp(al_sym("src_bytes"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("downcase_src"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bkts"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w2p_sym_find_range",
          al_sym("cur"),
          int64_t{0},
          al_sym("src_bytes"),
          al_sym("slen"),
          al_sym("h"),
          al_sym("downcase_src")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_copy_lower",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("m80"), al_sym("i64"), int64_t{-9187201950435737472LL}),
          sexp(al_sym("c3f"), al_sym("i64"), int64_t{4557430888798830399LL}),
          sexp(al_sym("c25"), al_sym("i64"), int64_t{2676586395008836901LL}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{8}), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("j"))),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), al_sym("m80")), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("up"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("+"), al_sym("w"), al_sym("c3f")),
                        sexp(al_sym("+"), al_sym("w"), al_sym("c25"))
                      ),
                      al_sym("m80")
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("j"))),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("w"), sexp(al_sym("shr"), al_sym("up"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("e8"), al_sym("i64"), sexp(al_sym("+"), al_sym("j"), int64_t{8})),
                  sexp(al_sym("k"), al_sym("i64"), al_sym("j"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("e8")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("k"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
                      sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dst")),
                      al_sym("k"),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("j"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("c"), int64_t{65}), int64_t{26}),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{32}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("dst")),
              al_sym("j"),
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_perm_sym_str_ptr",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("stot"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("slen")), int64_t{8}),
              int64_t{-8}
            )
          ),
          sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("call"), "rt_perm_alloc", al_sym("stot"))),
          sexp(al_sym("spp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sp"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("spp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("stot"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("spp"), int64_t{8}, al_sym("slen")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_copy_lower",
          sexp(al_sym("+"), al_sym("sp"), int64_t{16}),
          al_sym("buf"),
          al_sym("slen")
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), int64_t{16})),
          al_sym("slen"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(al_sym("ret"), al_sym("sp"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_perm_sym_str",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("os3"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w2p_perm_sym_str_ptr",
          sexp(al_sym("+"), al_sym("os3"), int64_t{16}),
          al_sym("slen")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_perm_alloc_sym",
      sexp(sexp(al_sym("tot"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("tot"), int64_t{64}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("tp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("te"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69944})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ap"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tp"), int64_t{63}), int64_t{-64})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("ap"), al_sym("tp")),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("ap"), int64_t{64}), al_sym("te"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69936})),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("ap"), int64_t{64})
                  ),
                  sexp(al_sym("ret"), al_sym("ap"))
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_perm_alloc", al_sym("tot"))
    )
  );
}

/// Part 4 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_intern_buf_miss (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_intern_buf_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("bkt"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bkts"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("slot_a"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
            ),
            sexp(
              al_sym("head0"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot_a")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("head0"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("found"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_sym_find_range",
                    al_sym("head0"),
                    int64_t{0},
                    al_sym("buf"),
                    al_sym("n"),
                    al_sym("h"),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("found")), int64_t{7}),
                sexp(al_sym("ret"), al_sym("found"))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("stot"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{8}),
                  int64_t{-8}
                )
              ),
              sexp(
                al_sym("np"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_perm_alloc_sym",
                  sexp(al_sym("+"), int64_t{32}, al_sym("stot"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("np"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("np"), int64_t{32}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("stot"), int64_t{8}), int64_t{16})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sp")),
                int64_t{8},
                al_sym("n")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_copy_lower",
                sexp(al_sym("+"), al_sym("sp"), int64_t{16}),
                al_sym("buf"),
                al_sym("n")
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), int64_t{16})),
                al_sym("n"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("np")),
                int64_t{0},
                int64_t{8216}
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("np")),
                int64_t{8},
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("sp"), int64_t{2}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("np")),
                int64_t{16},
                al_sym("h")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("head"), al_sym("i64"), al_sym("head0")),
                  sexp(al_sym("checked"), al_sym("i64"), al_sym("head0"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("head"), al_sym("checked")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("f2"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_w2p_sym_find_range",
                            al_sym("head"),
                            al_sym("checked"),
                            al_sym("buf"),
                            al_sym("n"),
                            al_sym("h"),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("f2")), int64_t{7}),
                        sexp(al_sym("ret"), al_sym("f2"))
                      ),
                      sexp(al_sym("set!"), al_sym("checked"), al_sym("head"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("np")),
                    int64_t{24},
                    al_sym("head")
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                    sexp(
                      al_sym("cas"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("slot_a")),
                      int64_t{0},
                      al_sym("head"),
                      al_sym("np")
                    ),
                    sexp(
                      al_sym("if"),
                      al_sym("ok"),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("np"), int64_t{3}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("head"), al_sym("old"))
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("stot"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{8}),
                int64_t{-8}
              )
            ),
            sexp(
              al_sym("np"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_perm_alloc_sym",
                sexp(al_sym("+"), int64_t{32}, al_sym("stot"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("np"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("np"), int64_t{32})),
              sexp(al_sym("spp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
              sexp(al_sym("npp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("np"))),
              sexp(
                al_sym("bkts"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("slot_a"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
              ),
              sexp(
                al_sym("head"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot_a")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("spp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("stot"), int64_t{8}), int64_t{16})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("spp"), int64_t{8}, al_sym("n")),
            sexp(
              al_sym("call-void"),
              "rt_w2p_copy_lower",
              sexp(al_sym("+"), al_sym("sp"), int64_t{16}),
              al_sym("buf"),
              al_sym("n")
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), int64_t{16})),
              al_sym("n"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{0}, int64_t{8216}),
            sexp(
              al_sym("store"),
              al_sym("val"),
              al_sym("npp"),
              int64_t{8},
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("sp"), int64_t{2}))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{16}, al_sym("h")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{24}, al_sym("head")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot_a")),
              int64_t{0},
              al_sym("np")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("np"), int64_t{3}))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nm"), al_sym("val"), sexp(al_sym("data"), "rt_d_empty"))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("n"), int64_t{512}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tmp_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_copy_lower",
                al_sym("tmp_i"),
                al_sym("buf"),
                al_sym("n")
              ),
              sexp(al_sym("set!"), al_sym("nm"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("i64->ptr"), al_sym("tmp_i")),
                al_sym("n")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                  sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("buf"), al_sym("ns")),
                      sexp(al_sym("u<"), al_sym("buf"), al_sym("ne"))
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("buf"), al_sym("os")),
                      sexp(al_sym("u<"), al_sym("buf"), al_sym("oe"))
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "rt_d_w2p_msg_intern_heap")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("nm"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
              sexp(
                al_sym("call-void"),
                "rt_w2p_copy_lower",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                  int64_t{16}
                ),
                al_sym("buf"),
                al_sym("n")
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(
              al_sym("slot_a"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                ),
                sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
              )
            ),
            sexp(
              al_sym("head"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot_a")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8216}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("nm")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("h")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("head")),
          sexp(
            al_sym("call-void"),
            "rt_rem_slot",
            sexp(al_sym("+"), al_sym("p"), int64_t{8}),
            sexp(al_sym("val->i64"), al_sym("nm"))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot_a")),
            int64_t{0},
            al_sym("p")
          ),
          sexp(al_sym("call-void"), "rt_w2p_sym_young", al_sym("bkt")),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{3}))
          )
        )
      )
    )
  );
}

/// Part 5 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enter_multicore (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_enter_multicore",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("slk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_sym_lock")),
          sexp(al_sym("sb_mc"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_freeze_enter"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("slk")),
        sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{2}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
            sexp(al_sym("tailcall"), "rt_w2s_freeze_leave", al_sym("sb_mc"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("weak-sym-head")), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bkts0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("poff"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("poff"), int64_t{131072}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bkts0"), al_sym("poff")))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
                  )
                ),
                sexp(al_sym("set!"), al_sym("poff"), sexp(al_sym("+"), al_sym("poff"), int64_t{4096}))
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
              int64_t{0},
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{2}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_freeze_leave",
              al_sym("sb_mc"),
              sexp(al_sym("call"), "rt_w2s_freeze_chain_gc")
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("bkts"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0}
              )
            ),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(al_sym("need_gc"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("bkt"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("bkt"), int64_t{16384}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pa"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("bkts"), sexp(al_sym("shl"), al_sym("bkt"), int64_t{3}))
                ),
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pa")), int64_t{0})
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("nxt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{24}
                      )
                    ),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("in_n"),
                      al_sym("b1"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("cur"), al_sym("ns")),
                        sexp(al_sym("u<"), al_sym("cur"), al_sym("ne"))
                      )
                    ),
                    sexp(
                      al_sym("in_o"),
                      al_sym("b1"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("cur"), al_sym("os")),
                        sexp(al_sym("u<"), al_sym("cur"), al_sym("oe"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("or"), al_sym("in_n"), al_sym("in_o")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("nv"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                        ),
                        sexp(
                          al_sym("fnv"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_w1s_freeze_val", al_sym("nv"))
                        ),
                        sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("call"), "rt_perm_alloc", int64_t{32})),
                        sexp(al_sym("npp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("np")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("np"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{0}, int64_t{8216}),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{8}, al_sym("fnv")),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{16}, al_sym("h")),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{24}, al_sym("nxt")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa")),
                            int64_t{0},
                            al_sym("np")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{0},
                            sexp(al_sym("or"), al_sym("np"), int64_t{1})
                          ),
                          sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("np"), int64_t{24})),
                          sexp(al_sym("set!"), al_sym("need_gc"), int64_t{1})
                        ),
                        sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("nv"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                        ),
                        sexp(
                          al_sym("fnv"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_w1s_freeze_val", al_sym("nv"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("fnv"), al_sym("nv")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur")),
                            int64_t{8},
                            al_sym("fnv")
                          ),
                          sexp(al_sym("set!"), al_sym("need_gc"), int64_t{1})
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("bkt"), sexp(al_sym("+"), al_sym("bkt"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wcur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-head")))),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("wcur"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wcur")),
                      int64_t{24}
                    )
                  ),
                  sexp(
                    al_sym("h"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wcur")),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("wbkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{16383})),
                  sexp(
                    al_sym("in_n"),
                    al_sym("b1"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("wcur"), al_sym("ns")),
                      sexp(al_sym("u<"), al_sym("wcur"), al_sym("ne"))
                    )
                  ),
                  sexp(
                    al_sym("in_o"),
                    al_sym("b1"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                      sexp(al_sym("u>="), al_sym("wcur"), al_sym("os")),
                      sexp(al_sym("u<"), al_sym("wcur"), al_sym("oe"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("or"), al_sym("in_n"), al_sym("in_o")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("nv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wcur")),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("fnv"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1s_freeze_val", al_sym("nv"))
                      ),
                      sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("call"), "rt_perm_alloc", int64_t{32})),
                      sexp(al_sym("npp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("np"))),
                      sexp(
                        al_sym("head"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("bkts")),
                          al_sym("wbkt"),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("np"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{0}, int64_t{8216}),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{8}, al_sym("fnv")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{16}, al_sym("h")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("npp"), int64_t{24}, al_sym("head")),
                        sexp(
                          al_sym("storex"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("bkts")),
                          al_sym("wbkt"),
                          int64_t{8},
                          int64_t{0},
                          al_sym("np")
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wcur")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("np"), int64_t{1})
                        ),
                        sexp(al_sym("set!"), al_sym("need_gc"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("nv"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wcur")),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("fnv"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1s_freeze_val", al_sym("nv"))
                      ),
                      sexp(
                        al_sym("head"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("bkts")),
                          al_sym("wbkt"),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("fnv"), al_sym("nv")),
                      sexp(al_sym("set!"), al_sym("need_gc"), int64_t{1})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wcur")),
                      int64_t{8},
                      al_sym("fnv")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wcur")),
                      int64_t{24},
                      al_sym("head")
                    ),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("bkts")),
                      al_sym("wbkt"),
                      int64_t{8},
                      int64_t{0},
                      al_sym("wcur")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("wcur"), al_sym("nxt"))
              )
            ),
            sexp(al_sym("tc-store"), al_sym("weak-sym-head"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_sym_young_clear")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("poff"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("poff"), int64_t{131072}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bkts"), al_sym("poff")))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("poff"), sexp(al_sym("+"), al_sym("poff"), int64_t{4096}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc_mc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc_mc"), int64_t{73712})),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc_mc"), int64_t{73720})),
              int64_t{0},
              int64_t{-1}
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{2}),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("slk")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("gc_mc"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("call"), "rt_w2s_freeze_chain_roots"), al_sym("need_gc"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("gc_mc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_gc_entry")
              )
            ),
            sexp(al_sym("tailcall"), "rt_w2s_freeze_leave", al_sym("sb_mc"), al_sym("gc_mc"))
          )
        )
      )
    )
  );
}

/// Part 6 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_thread_tc .. rt_w2p_dead_push (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_alloc_thread_tc",
      sexp(
        sexp(al_sym("local_id"), al_sym("i64")),
        sexp(al_sym("kind"), al_sym("i64")),
        sexp(al_sym("nursery_sz"), al_sym("i64")),
        sexp(al_sym("stack_guard"), al_sym("i64")),
        sexp(al_sym("cap_base"), al_sym("i64")),
        sexp(al_sym("cap_bump"), al_sym("i64")),
        sexp(al_sym("cap_end"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{131072},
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
            sexp(al_sym("<="), al_sym("tc"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("tc"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ns"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("ne"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("os"), al_sym("i64"), al_sym("cap_base")),
            sexp(al_sym("oe"), al_sym("i64"), al_sym("cap_end")),
            sexp(al_sym("ob"), al_sym("i64"), al_sym("cap_bump")),
            sexp(al_sym("rb"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("rcap"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nursery_sz"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("ns"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("nursery_sz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("ne"),
                sexp(al_sym("+"), al_sym("ns"), al_sym("nursery_sz"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rbytes"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
                      int64_t{16384},
                      int64_t{4096}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("rcap"), sexp(al_sym("shr"), al_sym("rbytes"), int64_t{3})),
                sexp(
                  al_sym("set!"),
                  al_sym("rb"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("rbytes"),
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("rb"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("rb"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns"), al_sym("nursery_sz")),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
              sexp(
                al_sym("nid"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{0}, al_sym("tc")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("tp"),
              int64_t{8},
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
                sexp(al_sym("and"), al_sym("local_id"), int64_t{4294967295LL})
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{16}, al_sym("ns")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{24}, al_sym("ne")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{32}, al_sym("nursery_sz")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("os")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("oe")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("ob")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("fb_nsz"), al_sym("i64"), al_sym("nursery_sz"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("fb_nsz"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_semi_sz"))),
                  sexp(
                    al_sym("set!"),
                    al_sym("fb_nsz"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("s"), int64_t{2097152}),
                      int64_t{2097152},
                      al_sym("s")
                    )
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{80}, al_sym("fb_nsz"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{120}, al_sym("rb")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{136}, al_sym("rcap")),
            sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{232}, sexp(nullptr)),
            sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{240}, sexp(nullptr)),
            sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{248}, sexp(nullptr)),
            sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{256}, sexp(nullptr)),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{272}, al_sym("kind")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{504}, al_sym("stack_guard")),
            sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{65480}, sexp(nullptr)),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{69648}, int64_t{0}),
            sexp(al_sym("ret"), al_sym("tc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_dead_push",
      sexp(
        sexp(al_sym("sbase"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("tid"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("node"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{40})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("node"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("node"))),
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_dead_thr_lock")),
              sexp(
                al_sym("hd_addr"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_head"))
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, al_sym("sbase")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{8}, al_sym("ssz")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{16}, al_sym("tc")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{24}, al_sym("tid")),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("np"),
              int64_t{32},
              sexp(al_sym("load"), al_sym("i64"), al_sym("hd_addr"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("hd_addr"), int64_t{0}, al_sym("node")),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
          )
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
            int64_t{0},
            int64_t{-1}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
              int64_t{0},
              int64_t{-1}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
              int64_t{0},
              int64_t{-1}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Part 7 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_tid_dead_p .. rt_w2p_reap_dead_threads (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_tid_dead_p",
      sexp(sexp(al_sym("tid"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tid"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("progn"))),
        sexp(
          al_sym("linux"),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_pal_thread_tryjoin", al_sym("tid")))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
          sexp(
            al_sym("pfx"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_proc_task"))
            )
          )
        ),
        sexp(al_sym("memcpy"), al_sym("pbuf"), al_sym("pfx"), int64_t{16}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
            sexp(al_sym("u"), al_sym("i64"), al_sym("tid")),
            sexp(al_sym("len_d"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("u"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("tmp"),
              al_sym("len_d"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("u"), int64_t{10}), int64_t{48})
              )
            ),
            sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("udiv"), al_sym("u"), int64_t{10})),
            sexp(al_sym("set!"), al_sym("len_d"), sexp(al_sym("+"), al_sym("len_d"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("len_d")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("pbuf"),
                sexp(al_sym("+"), int64_t{16}, al_sym("i")),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  al_sym("tmp"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("len_d"), int64_t{1}), al_sym("i"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("pbuf"),
            sexp(al_sym("+"), int64_t{16}, al_sym("len_d")),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("openat"),
                  int64_t{-100},
                  sexp(al_sym("ptr->i64"), al_sym("pbuf")),
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fd"), int64_t{-2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dfd"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("openat"),
                      int64_t{-100},
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_proc_task")),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("dfd"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("dfd")),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_reap_dead_threads",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("progn"))),
        sexp(al_sym("portable"), sexp(al_sym("call-void"), "rt_lib_drain_orphans"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_dead_thr_lock")),
          sexp(
            al_sym("hd_addr"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_dead_thr_head"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("hd_addr"), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("list"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("hd_addr"), int64_t{0})
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("hd_addr"), int64_t{0}, int64_t{0}),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("keep"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("cur"), al_sym("i64"), al_sym("list"))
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
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("tid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{24}
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("apple"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{16}
                              ),
                              int64_t{192}
                            )
                          ),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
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
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("tid")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                          ),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb"), al_sym("ssz"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072})
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{32},
                          al_sym("keep")
                        ),
                        sexp(al_sym("set!"), al_sym("keep"), al_sym("cur"))
                      )
                    )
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
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{16}
                              ),
                              int64_t{192}
                            )
                          ),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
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
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_pal_thread_join", al_sym("tid"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                          ),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb"), al_sym("ssz"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072})
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{32},
                          al_sym("keep")
                        ),
                        sexp(al_sym("set!"), al_sym("keep"), al_sym("cur"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_tid_dead_p", al_sym("tid")), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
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
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("ssz"), int64_t{0})
                          ),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb"), al_sym("ssz"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072})
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{32},
                          al_sym("keep")
                        ),
                        sexp(al_sym("set!"), al_sym("keep"), al_sym("cur"))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("keep"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tail"), al_sym("i64"), al_sym("keep"))),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tail")),
                        int64_t{32}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("tail"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tail")),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tail")),
                    int64_t{32},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("hd_addr"), int64_t{0})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("hd_addr"), int64_t{0}, al_sym("keep"))
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 8 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_alloc (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_msg_alloc",
      sexp(sexp(al_sym("cap_hint"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("cap_hint"), int64_t{67108864}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("need"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cap_hint"), int64_t{24}), int64_t{4095}),
              int64_t{-4096}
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
          ),
          sexp(
            al_sym("nsh"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{14},
              int64_t{12}
            )
          ),
          sexp(
            al_sym("ncap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{64},
              int64_t{256}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("need"), al_sym("nsz")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_msg_slab_lock")),
              sexp(al_sym("lkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lk"))),
              sexp(
                al_sym("hd_a"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_msg_slab_head"))
              ),
              sexp(
                al_sym("cnt_a"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_msg_slab_cnt"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hd_a"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("hd_a"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("cnt_a"),
                    int64_t{0},
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("cnt_a"), int64_t{0}),
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("n")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("n")),
                    int64_t{8},
                    al_sym("nsz")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("n")),
                    int64_t{16},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), al_sym("n"))
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bm"),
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
                sexp(al_sym("nper"), al_sym("i64"), sexp(al_sym("shr"), int64_t{65536}, al_sym("nsh")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("bm"), int64_t{0}),
                  sexp(al_sym("u<="), al_sym("bm"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{1})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), sexp(al_sym("-"), al_sym("nper"), int64_t{1})),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("k"), al_sym("nsh")))
                        ),
                        int64_t{0},
                        sexp(
                          al_sym("+"),
                          al_sym("bm"),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("k"), int64_t{1}), al_sym("nsh"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("xchg"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{1}),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cnt"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("cnt_a"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("<"),
                        sexp(al_sym("+"), al_sym("cnt"), sexp(al_sym("-"), al_sym("nper"), int64_t{1})),
                        al_sym("ncap")
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("-"), int64_t{65536}, al_sym("nsz")))
                          ),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("hd_a"), int64_t{0})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("hd_a"),
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("bm"), al_sym("nsz"))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("cnt_a"),
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("cnt"), sexp(al_sym("-"), al_sym("nper"), int64_t{1}))
                        ),
                        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0}),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("munmap"),
                          sexp(al_sym("+"), al_sym("bm"), al_sym("nsz")),
                          sexp(al_sym("-"), int64_t{65536}, al_sym("nsz"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bm")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bm")),
                    int64_t{8},
                    al_sym("nsz")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bm")),
                    int64_t{16},
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), al_sym("bm"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("need"), al_sym("nsz"))
          )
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
                al_sym("need"),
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
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            int64_t{8},
            al_sym("need")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            int64_t{16},
            int64_t{0}
          ),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    )
  );
}

/// Part 9 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free_sbins (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_msg_free_sbins",
      sexp(
        sexp(al_sym("cur_in"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("depth"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym(">="), al_sym("depth"), int64_t{260}),
          sexp(al_sym("u>="), al_sym("cur_in"), al_sym("end"))
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("cur_in")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur_in"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cur"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{1}),
            sexp(al_sym("=="), al_sym("op"), int64_t{8}),
            sexp(al_sym("=="), al_sym("op"), int64_t{11})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("cur"), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{10}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                ),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("sv"), int64_t{2}), int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("m")),
                    int64_t{8},
                    int64_t{-1}
                  ),
                  int64_t{1}
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("m"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{3}),
            sexp(al_sym("=="), al_sym("op"), int64_t{4}),
            sexp(al_sym("=="), al_sym("op"), int64_t{15})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("n"), sexp(al_sym("-"), al_sym("end"), al_sym("p0"))),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p0"), al_sym("n"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{12}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                  )
                ),
                sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{12})),
                sexp(al_sym("lb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{2}))
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("lb"), sexp(al_sym("-"), al_sym("end"), al_sym("p0"))),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p0"), al_sym("lb"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("cur"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_msg_free_sbins",
                  al_sym("c"),
                  al_sym("end"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("c"), al_sym("end"))
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
                  ),
                  int64_t{5}
                ),
                sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1})),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_free_sbins",
                    al_sym("c"),
                    al_sym("end"),
                    sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{6}),
            sexp(al_sym("=="), al_sym("op"), int64_t{7})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4})),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{1}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_free_sbins",
                    al_sym("c"),
                    al_sym("end"),
                    sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("ret"), al_sym("c"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{12}),
            sexp(al_sym("=="), al_sym("op"), int64_t{21}),
            sexp(al_sym("=="), al_sym("op"), int64_t{16}),
            sexp(al_sym("=="), al_sym("op"), int64_t{17}),
            sexp(al_sym("=="), al_sym("op"), int64_t{18})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4})),
                sexp(
                  al_sym("eb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{21})
                    ),
                    int64_t{8},
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{16}),
                        sexp(al_sym("=="), al_sym("op"), int64_t{17})
                      ),
                      int64_t{4},
                      int64_t{1}
                    )
                  )
                ),
                sexp(al_sym("db"), al_sym("i64"), sexp(al_sym("*"), al_sym("cnt"), al_sym("eb")))
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("db"), sexp(al_sym("-"), al_sym("end"), al_sym("p0"))),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("p0"), al_sym("db"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("op"), int64_t{13}),
            sexp(al_sym("=="), al_sym("op"), int64_t{14})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nf"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_free_sbins",
                    sexp(al_sym("+"), al_sym("cur"), int64_t{4}),
                    al_sym("end"),
                    sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                  )
                ),
                sexp(al_sym("db"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nf"), int64_t{3}))
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("db"), sexp(al_sym("-"), al_sym("end"), al_sym("c")))
                  ),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("c"), al_sym("db"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{19}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pend"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                ),
                sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("pend"))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_w2p_msg_free_sbins",
                sexp(al_sym("+"), al_sym("cur"), int64_t{8}),
                al_sym("end"),
                sexp(al_sym("+"), al_sym("depth"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{20}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{20}), al_sym("end")),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      )
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{20})),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_free_sbins",
                    al_sym("c"),
                    al_sym("end"),
                    sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("ret"), al_sym("c"))
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 10 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free .. rt_w2p_sbin_register (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_msg_free",
      sexp(sexp(al_sym("msg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("msg"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("msg"))),
          sexp(
            al_sym("fl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{16})
          ),
          sexp(
            al_sym("ab"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{8})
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
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{58}), int64_t{1}),
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_xf_release_refs",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("msg"), int64_t{48}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{32})
                ),
                sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{40})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{62}), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{60}), int64_t{1}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("plen"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("fl"), int64_t{4294967295LL})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_free_sbins",
                    sexp(al_sym("+"), al_sym("msg"), int64_t{24}),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("msg"), int64_t{24}), al_sym("plen")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{61}), int64_t{1}),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tok"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{32}), int64_t{2097151})
                  ),
                  sexp(al_sym("gen"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_remote_pend")),
                  int64_t{0},
                  sexp(al_sym("-"), int64_t{0}, al_sym("ab"))
                ),
                sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("and"), al_sym("tok"), int64_t{255})),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("slot_p"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("sym-addr"), "rt_conn_pend"),
                          sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
                        )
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
                          al_sym("cur"),
                          al_sym("i64"),
                          sexp(al_sym("load-acq"), al_sym("i64"), al_sym("slot_p"), int64_t{0})
                        ),
                        sexp(
                          al_sym("cgen"),
                          al_sym("i64"),
                          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("cur"), int64_t{48}), int64_t{8191})
                        ),
                        sexp(
                          al_sym("cnt"),
                          al_sym("i64"),
                          sexp(al_sym("and"), al_sym("cur"), int64_t{1099511627775LL})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("cgen"), al_sym("gen")),
                          sexp(al_sym("u<"), al_sym("cnt"), al_sym("ab"))
                        ),
                        sexp(al_sym("break"))
                      ),
                      sexp(
                        al_sym("let-mv"),
                        sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                        sexp(
                          al_sym("cas"),
                          al_sym("i64"),
                          al_sym("slot_p"),
                          int64_t{0},
                          al_sym("cur"),
                          sexp(al_sym("-"), al_sym("cur"), al_sym("ab"))
                        ),
                        sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ab"), int64_t{1}),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_poa_unref",
            sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ab"), int64_t{256}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sc"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("slk"), al_sym("i64"), sexp(al_sym("+"), al_sym("sc"), int64_t{2128})),
                  sexp(al_sym("slkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("slk"))),
                  sexp(
                    al_sym("shd_a"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2136}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("xchg"), al_sym("i64"), al_sym("slkp"), int64_t{0}, int64_t{1}),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("slk"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mp"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("shd_a"), int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("shd_a"), int64_t{0}, al_sym("msg")),
                sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slkp"), int64_t{0}, int64_t{0}),
                sexp(al_sym("ret"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            al_sym("ab"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_msg_slab_lock")),
              sexp(al_sym("lkp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lk"))),
              sexp(
                al_sym("hd_a"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_msg_slab_head"))
              ),
              sexp(
                al_sym("cnt_a"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_msg_slab_cnt"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cnt_a"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  al_sym("cnt"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    int64_t{64},
                    int64_t{256}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("mp"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("hd_a"), int64_t{0})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("hd_a"), int64_t{0}, al_sym("msg")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("cnt_a"),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("ret"))
                )
              )
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lkp"), int64_t{0}, int64_t{0})
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_xf_blk_release", al_sym("msg"), al_sym("ab"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_drain_dead",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tab")),
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("cur"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{16},
            int64_t{0}
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                ),
                sexp(
                  al_sym("enc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{40})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("enc"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("!="), al_sym("enc"), int64_t{7})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_msg_free",
                  sexp(al_sym("and"), al_sym("enc"), int64_t{-8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{8},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                  int64_t{16384},
                  int64_t{4096}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{16},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("cur")),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_drop",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_slab_drop_tc",
        sexp(al_sym("tc-load"), al_sym("base")),
        al_sym("m")
      )
    )
  );
}

/// Grow the shared slab table without mutating the original on mapping failure.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_sbin_register_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_grow",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("tab"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            )
          ),
          sexp(
            al_sym("len"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            )
          ),
          sexp(
            al_sym("ncap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cap"), int64_t{0}),
              int64_t{128},
              sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
            )
          ),
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("ncap"))
          ),
          sexp(
            al_sym("ntab"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("sz"),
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
            sexp(al_sym("<="), al_sym("ntab"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("ntab"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ntab")),
          int64_t{0},
          al_sym("ncap")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ntab")),
          int64_t{8},
          al_sym("len")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntab"), int64_t{16})),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
              sexp(al_sym("shl"), al_sym("len"), int64_t{3})
            ),
            sexp(al_sym("call-void"), "rt_w1s_sbin_reindex", al_sym("ntab"), al_sym("len")),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("tab"),
              sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("cap"))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
          int64_t{0},
          al_sym("ntab")
        ),
        sexp(al_sym("ret"), al_sym("ntab"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_register_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          ),
          sexp(al_sym("slot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("len"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("slot"),
              sexp(al_sym("call"), "rt_w1s_sbin_slot", al_sym("tab"), al_sym("m"))
            ),
            sexp(
              al_sym("if"),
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
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("set!"),
              al_sym("len"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
            sexp(
              al_sym(">="),
              al_sym("len"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("tab"),
              sexp(al_sym("call"), "rt_w2p_sbin_grow", al_sym("tc"), al_sym("tab"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("slot"),
              sexp(al_sym("call"), "rt_w1s_sbin_slot", al_sym("tab"), al_sym("m"))
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
          al_sym("len"),
          int64_t{8},
          int64_t{0},
          al_sym("m")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{0},
          sexp(al_sym("+"), al_sym("len"), int64_t{1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tab")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("len"), int64_t{1})
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("m")),
          int64_t{8},
          int64_t{1}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
              int64_t{0}
            ),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
              int64_t{0}
            ),
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_register",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w2p_sbin_register_tc",
        sexp(al_sym("tc-load"), al_sym("base")),
        al_sym("m")
      )
    )
  );
}

/// Part 11 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_sbin_release_all_tc .. rt_w2p_enc_u64 (7 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_release_all_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("unmap_tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
            sexp(
              al_sym("direct"),
              al_sym("b1"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("unmap_tab"), int64_t{0}),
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
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ep")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0}
                    ),
                    int64_t{-2}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                al_sym("direct"),
                sexp(al_sym("call-void"), "rt_w1s_los_drop", al_sym("m")),
                sexp(al_sym("call-void"), "rt_w1s_slab_drop_tc", al_sym("tc"), al_sym("m"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("unmap_tab"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bytes"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("cap"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tab"), al_sym("bytes"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("bytes"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("len"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1s_sbin_reindex", al_sym("tab"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sbin_release_all",
      sexp(sexp(al_sym("unmap_tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w2p_sbin_release_all_tc",
        sexp(al_sym("tc-load"), al_sym("base")),
        al_sym("unmap_tab")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_abort",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("err_kind"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("used"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          ),
          sexp(
            al_sym("no_throw"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{32})
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{40}, al_sym("err_kind")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old_fl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{16})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("m")),
              int64_t{16},
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("old_fl"), sexp(al_sym("shl"), int64_t{1}, int64_t{60})),
                al_sym("used")
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{0}, int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("m"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("no_throw"), int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("err_kind"), int64_t{1}),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("err_kind"), int64_t{2}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("err_kind"), int64_t{3}),
              sexp(al_sym("call-void"), "rt_sb_stack_err"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("err_kind"), int64_t{4}),
                sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_unser"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_reserve",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("old_msg"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("old_msg"), int64_t{0}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("used"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            ),
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
            ),
            sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), al_sym("used")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("rem"), al_sym("need")),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("is_rem"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{24})
              ),
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_rem"), int64_t{1}),
                  int64_t{16781312},
                  int64_t{67108864}
                )
              ),
              sexp(
                al_sym("old_ab"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("old_msg")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("req"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{24}, al_sym("used")), al_sym("need"))
              ),
              sexp(al_sym("new_ab"), al_sym("i64"), sexp(al_sym("shl"), al_sym("old_ab"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("new_ab"), al_sym("req")),
              sexp(
                al_sym("set!"),
                al_sym("new_ab"),
                sexp(al_sym("shl"), al_sym("new_ab"), int64_t{1})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("new_ab"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("new_ab"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("new_ab"), al_sym("lim")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0}),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_msg_alloc",
                    sexp(al_sym("-"), al_sym("new_ab"), int64_t{24})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nm"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{2}),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("nm")),
                sexp(al_sym("i64->ptr"), al_sym("old_msg")),
                sexp(al_sym("+"), int64_t{24}, al_sym("used"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("nm")),
                int64_t{8},
                al_sym("new_ab")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("old_msg")),
                int64_t{16},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("old_msg")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ep2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ep2"), int64_t{0}, al_sym("nm")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ep2"),
                  int64_t{16},
                  sexp(al_sym("-"), al_sym("new_ab"), int64_t{24})
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_u8",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("u>="),
              al_sym("u"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("est")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{1}),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
          al_sym("u"),
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("b"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("est")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("u"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_u32",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("u"), int64_t{4}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("est")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{4}),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
          al_sym("u"),
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("v"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("est")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("u"), int64_t{4})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_u64",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("u"), int64_t{8}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("est")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{8}),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
          al_sym("u"),
          al_sym("v")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("est")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("u"), int64_t{8})
        )
      )
    )
  );
}

/// Part 12 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_bytes .. rt_w2p_enc_str (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_bytes",
      sexp(
        sexp(al_sym("est"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("<="), al_sym("n"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("u"), al_sym("n")),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), al_sym("n")),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dst"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("n"), int64_t{64}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
                sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  al_sym("k"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("k"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("k"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("dst")),
              sexp(al_sym("i64->ptr"), al_sym("src")),
              al_sym("n")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("est")),
          int64_t{8},
          sexp(al_sym("+"), al_sym("u"), al_sym("n"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_str",
      sexp(sexp(al_sym("est"), al_sym("i64")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(
            al_sym("is_rem"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("est")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("is_rem"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("slen"), int64_t{4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{9}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"))
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("obj"), int64_t{16})),
                  int64_t{8},
                  int64_t{1}
                ),
                sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{10}),
                sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("w")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m_cur"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m_cur"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                      int64_t{16},
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                          int64_t{16}
                        ),
                        sexp(al_sym("shl"), int64_t{1}, int64_t{60})
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{67108864}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{1}),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{9}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("mbytes"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{4128}), int64_t{-4096})
                ),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("mbytes"),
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
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{2}),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("m"))),
                  sexp(
                    al_sym("atotb"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{24}), int64_t{-8})
                  ),
                  sexp(
                    al_sym("shdr"),
                    al_sym("i64"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("atotb"), int64_t{8}), int64_t{144})
                  ),
                  sexp(
                    al_sym("obj2"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("mbytes")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{1}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{16}, al_sym("shdr")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{24}, al_sym("slen")),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{32})),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj2"), int64_t{16})),
                  al_sym("slen")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{32})),
                  al_sym("slen"),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{10}),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_enc_u64",
                  al_sym("est"),
                  sexp(al_sym("or"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), int64_t{2})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m_cur"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m_cur"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                      int64_t{16},
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                          int64_t{16}
                        ),
                        sexp(al_sym("shl"), int64_t{1}, int64_t{60})
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
            ),
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            ),
            sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), int64_t{5}, al_sym("slen")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), al_sym("u"), al_sym("need")),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), al_sym("need")),
              sexp(
                al_sym("set!"),
                al_sym("m"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
              ),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
              ),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("bp")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("bp")),
              int64_t{1},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("slen"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("slen"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                  ),
                  sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("slen")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dp"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5})),
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("slen")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("est")),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), al_sym("need"))
            )
          )
        )
      )
    )
  );
}

/// Part 13 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_hnode (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_enc_hnode",
      sexp(
        sexp(al_sym("est"), al_sym("i64")),
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("depth"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hn")))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("w"), int64_t{7}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7})),
            sexp(
              al_sym("sb_fast"),
              al_sym("b1"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("<="), al_sym("depth"), int64_t{256})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1}))
                ),
                sexp(
                  al_sym("pk"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})
                ),
                sexp(
                  al_sym("pv"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_enc_val",
                al_sym("est"),
                al_sym("pk"),
                al_sym("depth")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                  int64_t{0}
                ),
                sexp(al_sym("ret"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_enc_val",
                al_sym("est"),
                al_sym("pv"),
                al_sym("depth")
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("!="), al_sym("tg"), int64_t{5}), sexp(al_sym("ret"))),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{8}
                )
              ),
              sexp(al_sym("off"), al_sym("i64"), int64_t{16})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("off"), al_sym("totb")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("el"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                      ),
                      al_sym("off")
                    )
                  ),
                  sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pp"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("pk"),
                        al_sym("val"),
                        sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})
                      ),
                      sexp(
                        al_sym("pv"),
                        al_sym("val"),
                        sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})
                      ),
                      sexp(al_sym("pkw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk"))),
                      sexp(al_sym("kdone"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      al_sym("sb_fast"),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
                          sexp(
                            al_sym("m"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
                          ),
                          sexp(
                            al_sym("u"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
                          ),
                          sexp(
                            al_sym("cap"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
                          )
                        ),
                        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{3}),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("ns"),
                                al_sym("val"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("val"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pkw"), int64_t{3})),
                                  int64_t{8}
                                )
                              ),
                              sexp(
                                al_sym("no"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ns")), int64_t{2})
                              ),
                              sexp(
                                al_sym("nl"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("u<="), al_sym("nl"), int64_t{56}),
                                sexp(
                                  al_sym("u<="),
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{13}), al_sym("nl")),
                                  al_sym("cap")
                                )
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("bp"),
                                    al_sym("i64"),
                                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                                  )
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("bp")),
                                  int64_t{0},
                                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("bp")),
                                  int64_t{1},
                                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("nl"))
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("dp"),
                                      al_sym("ptr"),
                                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                                    ),
                                    sexp(
                                      al_sym("sp"),
                                      al_sym("ptr"),
                                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16}))
                                    ),
                                    sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("while"),
                                    sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("dp"),
                                      al_sym("k"),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                                    ),
                                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                                  )
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("ep"),
                                  int64_t{8},
                                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{5}), al_sym("nl"))
                                ),
                                sexp(al_sym("set!"), al_sym("kdone"), int64_t{1})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{0}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("u"), int64_t{9}), al_sym("cap"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("bp"),
                                  al_sym("ptr"),
                                  sexp(
                                    al_sym("i64->ptr"),
                                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("bp"),
                                int64_t{0},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("bp"),
                                int64_t{1},
                                sexp(al_sym("sar"), al_sym("pkw"), int64_t{3})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("ep"),
                                int64_t{8},
                                sexp(al_sym("+"), al_sym("u"), int64_t{9})
                              ),
                              sexp(al_sym("set!"), al_sym("kdone"), int64_t{1})
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("kdone"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_w2p_enc_val",
                        al_sym("est"),
                        al_sym("pk"),
                        al_sym("depth")
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
                        sexp(
                          al_sym("m"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
                        ),
                        sexp(al_sym("vdone"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret"))),
                      sexp(
                        al_sym("if"),
                        al_sym("sb_fast"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("pvw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
                            sexp(
                              al_sym("u"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
                            ),
                            sexp(
                              al_sym("cap"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pvw"), int64_t{7}), int64_t{0}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("u"), int64_t{9}), al_sym("cap"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("bp"),
                                  al_sym("ptr"),
                                  sexp(
                                    al_sym("i64->ptr"),
                                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("bp"),
                                int64_t{0},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("bp"),
                                int64_t{1},
                                sexp(al_sym("sar"), al_sym("pvw"), int64_t{3})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("ep"),
                                int64_t{8},
                                sexp(al_sym("+"), al_sym("u"), int64_t{9})
                              ),
                              sexp(al_sym("set!"), al_sym("vdone"), int64_t{1})
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), al_sym("pvw"), int64_t{7}),
                                sexp(al_sym("u<"), al_sym("u"), al_sym("cap"))
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
                                  al_sym("u"),
                                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("ep"),
                                  int64_t{8},
                                  sexp(al_sym("+"), al_sym("u"), int64_t{1})
                                ),
                                sexp(al_sym("set!"), al_sym("vdone"), int64_t{1})
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pvw"), int64_t{7}), int64_t{2}),
                                sexp(
                                  al_sym("let*"),
                                  sexp(
                                    sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("pvw"), int64_t{2})),
                                    sexp(
                                      al_sym("sl"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("and"),
                                      sexp(al_sym("u<="), al_sym("sl"), int64_t{56}),
                                      sexp(
                                        al_sym("u<="),
                                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{13}), al_sym("sl")),
                                        al_sym("cap")
                                      )
                                    ),
                                    sexp(
                                      al_sym("let"),
                                      sexp(
                                        sexp(
                                          al_sym("bp"),
                                          al_sym("i64"),
                                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                                        )
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("bp")),
                                        int64_t{0},
                                        sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i32"),
                                        sexp(al_sym("i64->ptr"), al_sym("bp")),
                                        int64_t{1},
                                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("sl"))
                                      ),
                                      sexp(
                                        al_sym("let"),
                                        sexp(
                                          sexp(
                                            al_sym("dp"),
                                            al_sym("ptr"),
                                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                                          ),
                                          sexp(
                                            al_sym("sp"),
                                            al_sym("ptr"),
                                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("so"), int64_t{16}))
                                          ),
                                          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                                        ),
                                        sexp(
                                          al_sym("while"),
                                          sexp(al_sym("<"), al_sym("k"), al_sym("sl")),
                                          sexp(
                                            al_sym("store"),
                                            al_sym("i64"),
                                            al_sym("dp"),
                                            al_sym("k"),
                                            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                                          ),
                                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                                        )
                                      ),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        al_sym("ep"),
                                        int64_t{8},
                                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{5}), al_sym("sl"))
                                      ),
                                      sexp(al_sym("set!"), al_sym("vdone"), int64_t{1})
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pvw"), int64_t{7}), int64_t{3}),
                                  sexp(
                                    al_sym("let*"),
                                    sexp(
                                      sexp(
                                        al_sym("ns"),
                                        al_sym("val"),
                                        sexp(
                                          al_sym("load"),
                                          al_sym("val"),
                                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pvw"), int64_t{3})),
                                          int64_t{8}
                                        )
                                      ),
                                      sexp(
                                        al_sym("no"),
                                        al_sym("i64"),
                                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ns")), int64_t{2})
                                      ),
                                      sexp(
                                        al_sym("nl"),
                                        al_sym("i64"),
                                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("and"),
                                        sexp(al_sym("u<="), al_sym("nl"), int64_t{56}),
                                        sexp(
                                          al_sym("u<="),
                                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{13}), al_sym("nl")),
                                          al_sym("cap")
                                        )
                                      ),
                                      sexp(
                                        al_sym("let"),
                                        sexp(
                                          sexp(
                                            al_sym("bp"),
                                            al_sym("i64"),
                                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                                          )
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i8"),
                                          sexp(al_sym("i64->ptr"), al_sym("bp")),
                                          int64_t{0},
                                          sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("bp")),
                                          int64_t{1},
                                          sexp(al_sym("trunc"), al_sym("i32"), al_sym("nl"))
                                        ),
                                        sexp(
                                          al_sym("let"),
                                          sexp(
                                            sexp(
                                              al_sym("dp"),
                                              al_sym("ptr"),
                                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                                            ),
                                            sexp(
                                              al_sym("sp"),
                                              al_sym("ptr"),
                                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16}))
                                            ),
                                            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                                          ),
                                          sexp(
                                            al_sym("while"),
                                            sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
                                            sexp(
                                              al_sym("store"),
                                              al_sym("i64"),
                                              al_sym("dp"),
                                              al_sym("k"),
                                              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                                            ),
                                            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                                          )
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i64"),
                                          al_sym("ep"),
                                          int64_t{8},
                                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{5}), al_sym("nl"))
                                        ),
                                        sexp(al_sym("set!"), al_sym("vdone"), int64_t{1})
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
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vdone"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("call-void"),
                            "rt_w2p_enc_val",
                            al_sym("est"),
                            al_sym("pv"),
                            al_sym("depth")
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{5}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_w2p_enc_hnode",
                        al_sym("est"),
                        al_sym("el"),
                        al_sym("depth")
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                          int64_t{0}
                        ),
                        sexp(al_sym("ret"))
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{8}))
            )
          )
        )
      )
    )
  );
}

/// Piece 1 of rt_w2p_enc_val: outer let* head, fixnum/nil/t/cons/sym/str branches.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_piece_1() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u<="),
            sexp(al_sym("+"), al_sym("u"), int64_t{9}),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("bp"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("bp"),
              int64_t{1},
              sexp(al_sym("sar"), al_sym("w"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ep"),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), int64_t{9})
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{1}),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_u64",
          al_sym("est"),
          sexp(al_sym("sar"), al_sym("w"), int64_t{3})
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("w"), int64_t{7}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u<"),
            al_sym("u"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
              al_sym("u"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ep"),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), int64_t{1})
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{0}),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("v")),
          sexp(
            al_sym("sb_fast"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("<"), al_sym("depth"), int64_t{256})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                )
              ),
              sexp(
                al_sym("hd"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(
                al_sym("tl"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              ),
              sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hd"))),
              sexp(al_sym("htg"), al_sym("i64"), sexp(al_sym("and"), al_sym("hw"), int64_t{7})),
              sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
              ),
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret"))),
            sexp(
              al_sym("if"),
              al_sym("sb_fast"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("htg"), int64_t{0}),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("u"), int64_t{10}), al_sym("cap"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("bp"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("bp"),
                    int64_t{1},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("bp"),
                    int64_t{2},
                    sexp(al_sym("sar"), al_sym("hw"), int64_t{3})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ep"),
                    int64_t{8},
                    sexp(al_sym("+"), al_sym("u"), int64_t{10})
                  ),
                  sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("hw"), int64_t{7}),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("u"), int64_t{2}), al_sym("cap"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("bp"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("bp"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("bp"),
                      int64_t{1},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ep"),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("u"), int64_t{2})
                    ),
                    sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("htg"), int64_t{3}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("ns"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("hw"), int64_t{3})),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("no"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ns")), int64_t{2})
                        ),
                        sexp(
                          al_sym("nl"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<="), al_sym("nl"), int64_t{56}),
                          sexp(
                            al_sym("u<="),
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{14}), al_sym("nl")),
                            al_sym("cap")
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("bp"),
                              al_sym("i64"),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("bp")),
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("bp")),
                            int64_t{1},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("bp")),
                            int64_t{2},
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("nl"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("dp"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{6}))
                              ),
                              sexp(
                                al_sym("sp"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16}))
                              ),
                              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("dp"),
                                al_sym("k"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                              ),
                              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("ep"),
                            int64_t{8},
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{6}), al_sym("nl"))
                          ),
                          sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("htg"), int64_t{2}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("hw"), int64_t{2})),
                          sexp(
                            al_sym("sl"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("u<="), al_sym("sl"), int64_t{56}),
                            sexp(
                              al_sym("u<="),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{14}), al_sym("sl")),
                              al_sym("cap")
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("bp"),
                                al_sym("i64"),
                                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("bp")),
                              int64_t{0},
                              sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("bp")),
                              int64_t{1},
                              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("bp")),
                              int64_t{2},
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("sl"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("dp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{6}))
                                ),
                                sexp(
                                  al_sym("sp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("so"), int64_t{16}))
                                ),
                                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                              ),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym("<"), al_sym("k"), al_sym("sl")),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("dp"),
                                  al_sym("k"),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                                ),
                                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("ep"),
                              int64_t{8},
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), int64_t{6}), al_sym("sl"))
                            ),
                            sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("u"), al_sym("cap")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
                      al_sym("u"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ep"),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("u"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{5}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"))
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_enc_val",
                  al_sym("est"),
                  al_sym("hd"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cur"))),
            sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
            ),
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              al_sym("sb_fast"),
              sexp(al_sym("=="), al_sym("cw"), int64_t{7}),
              sexp(
                al_sym("u<"),
                al_sym("u"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
                al_sym("u"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ep"),
                int64_t{8},
                sexp(al_sym("+"), al_sym("u"), int64_t{1})
              ),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_val",
          al_sym("est"),
          al_sym("cur"),
          sexp(al_sym("+"), al_sym("depth"), int64_t{1})
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Piece 2 of rt_w2p_enc_val: f64 and keyword/special immediate branches.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_piece_2() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{3})),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("no"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ns")), int64_t{2})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
          ),
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), int64_t{5}, al_sym("nl")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("u"), al_sym("need")),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), al_sym("need")),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("bp"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
            ),
            sexp(
              al_sym("cap2"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("est")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("bp")),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("bp")),
            int64_t{1},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("nl"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("nl"), int64_t{64}),
              sexp(
                al_sym("u<="),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), al_sym("need")), int64_t{8}),
                al_sym("cap2")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                ),
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16}))
                ),
                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  al_sym("k"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5})),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16})),
              al_sym("nl")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("est")),
            int64_t{8},
            sexp(al_sym("+"), al_sym("u"), al_sym("need"))
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{24}),
              int64_t{0}
            ),
            sexp(al_sym("u>="), al_sym("slen"), int64_t{4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_str", al_sym("est"), al_sym("v")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
            ),
            sexp(
              al_sym("u"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
            ),
            sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), int64_t{5}, al_sym("slen")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), al_sym("u"), al_sym("need")),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), al_sym("need")),
              sexp(
                al_sym("set!"),
                al_sym("m"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
              ),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m"), int64_t{0}), sexp(al_sym("ret")))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
              ),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("cap2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("est")),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("bp")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("bp")),
              int64_t{1},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("slen"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("slen"), int64_t{64}),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u"), al_sym("need")), int64_t{8}),
                  al_sym("cap2")
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5}))
                  ),
                  sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("slen")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), int64_t{5})),
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("slen")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("est")),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), al_sym("need"))
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  );
}

/// Piece 3 of rt_w2p_enc_val: heap tag-5 subtag dispatch (first half).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_piece_3() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("hdr"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
          int64_t{0}
        )
      ),
      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          ),
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          ),
          sexp(
            al_sym("sb_fast"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("<"), al_sym("depth"), int64_t{256})
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u<="),
            sexp(al_sym("+"), al_sym("u"), int64_t{5}),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("bp"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{6})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("bp"),
              int64_t{1},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("n"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ep"),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), int64_t{5})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{6}),
            sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
              sexp(al_sym("etg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ew"), int64_t{7})),
              sexp(al_sym("ep2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
              sexp(
                al_sym("m2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{0})
              ),
              sexp(
                al_sym("u2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{8})
              ),
              sexp(
                al_sym("cap2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{16})
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("m2"), int64_t{0}), sexp(al_sym("ret"))),
            sexp(
              al_sym("if"),
              al_sym("sb_fast"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("etg"), int64_t{0}),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("u2"), int64_t{9}), al_sym("cap2"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bp2"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m2"), int64_t{24}), al_sym("u2"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("bp2"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("bp2"),
                    int64_t{1},
                    sexp(al_sym("sar"), al_sym("ew"), int64_t{3})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ep2"),
                    int64_t{8},
                    sexp(al_sym("+"), al_sym("u2"), int64_t{9})
                  ),
                  sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ew"), int64_t{7}),
                    sexp(al_sym("u<"), al_sym("u2"), al_sym("cap2"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m2"), int64_t{24})),
                      al_sym("u2"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ep2"),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("u2"), int64_t{1})
                    ),
                    sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("etg"), int64_t{3}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("ns"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{3})),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("no"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ns")), int64_t{2})
                        ),
                        sexp(
                          al_sym("nl"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("no")), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u<="), al_sym("nl"), int64_t{56}),
                          sexp(
                            al_sym("u<="),
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u2"), int64_t{13}), al_sym("nl")),
                            al_sym("cap2")
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("bp2"),
                              al_sym("i64"),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m2"), int64_t{24}), al_sym("u2"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("bp2")),
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("bp2")),
                            int64_t{1},
                            sexp(al_sym("trunc"), al_sym("i32"), al_sym("nl"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("dp"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp2"), int64_t{5}))
                              ),
                              sexp(
                                al_sym("sp"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("no"), int64_t{16}))
                              ),
                              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<"), al_sym("k"), al_sym("nl")),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("dp"),
                                al_sym("k"),
                                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                              ),
                              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("ep2"),
                            int64_t{8},
                            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u2"), int64_t{5}), al_sym("nl"))
                          ),
                          sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("etg"), int64_t{2}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("ew"), int64_t{2})),
                          sexp(
                            al_sym("sl"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("u<="), al_sym("sl"), int64_t{56}),
                            sexp(
                              al_sym("u<="),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u2"), int64_t{13}), al_sym("sl")),
                              al_sym("cap2")
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("bp2"),
                                al_sym("i64"),
                                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m2"), int64_t{24}), al_sym("u2"))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("bp2")),
                              int64_t{0},
                              sexp(al_sym("trunc"), al_sym("i8"), int64_t{3})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("bp2")),
                              int64_t{1},
                              sexp(al_sym("trunc"), al_sym("i32"), al_sym("sl"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("dp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp2"), int64_t{5}))
                                ),
                                sexp(
                                  al_sym("sp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("so"), int64_t{16}))
                                ),
                                sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                              ),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym("<"), al_sym("k"), al_sym("sl")),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("dp"),
                                  al_sym("k"),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("k"))
                                ),
                                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("ep2"),
                              int64_t{8},
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("u2"), int64_t{5}), al_sym("sl"))
                            ),
                            sexp(al_sym("set!"), al_sym("done"), int64_t{1})
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_enc_val",
                  al_sym("est"),
                  al_sym("el"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("root"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{16}
            )
          ),
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u<="),
            sexp(al_sym("+"), al_sym("u"), int64_t{5}),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("bp"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{7})
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("bp"),
              int64_t{1},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("cnt"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ep"),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), int64_t{5})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{7}),
            sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("cnt")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_hnode",
          al_sym("est"),
          al_sym("root"),
          sexp(al_sym("+"), al_sym("depth"), int64_t{1})
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Piece 4 of rt_w2p_enc_val: heap tag-5 subtag dispatch (second half).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_piece_4() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{216})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("raw0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
              int64_t{8},
              int64_t{11}
            )
          ),
          sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
          sexp(
            al_sym("raw_v"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{24}),
                  int64_t{1}
                ),
                sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("raw0"), int64_t{32}), int64_t{0})
              ),
              sexp(
                al_sym("or"),
                al_sym("raw0"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                    int64_t{0}
                  ),
                  int64_t{32}
                )
              ),
              al_sym("raw0")
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u<="),
            sexp(al_sym("+"), al_sym("u"), int64_t{9}),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{16})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{24}), al_sym("u"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("bp"),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("op"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{1}, al_sym("raw_v")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ep"),
              int64_t{8},
              sexp(al_sym("+"), al_sym("u"), int64_t{9})
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), al_sym("op")),
        sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("raw_v")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{56})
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_u8",
          al_sym("est"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
            int64_t{12},
            int64_t{21}
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("n")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
            int64_t{16}
          ),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{184})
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_u8",
          al_sym("est"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
            int64_t{16},
            int64_t{17}
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("n")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
            int64_t{16}
          ),
          sexp(al_sym("shl"), al_sym("n"), int64_t{2})
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{18}),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("n")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
            int64_t{16}
          ),
          al_sym("n")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{152})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("nf"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("tval"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_u8",
          al_sym("est"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            int64_t{13},
            int64_t{14}
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("nf")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_val",
          al_sym("est"),
          al_sym("tval"),
          sexp(al_sym("+"), al_sym("depth"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
            int64_t{16}
          ),
          sexp(al_sym("shl"), al_sym("nf"), int64_t{3})
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0}),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op2"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
          ),
          sexp(
            al_sym("bstr"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("op2"), int64_t{8})
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op2"), int64_t{16})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op2"), int64_t{24})
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{15}),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("slen")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
              int64_t{16}
            ),
            al_sym("off")
          ),
          al_sym("slen")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("is_rem"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("est")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_rem"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_reserve", al_sym("est"), int64_t{9}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pend"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
              sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
              sexp(al_sym("!="), al_sym("pend"), int64_t{2})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{64})),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{56})),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m_cur"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m_cur"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                    int64_t{16},
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("m_cur")),
                        int64_t{16}
                      ),
                      sexp(al_sym("shl"), int64_t{1}, int64_t{60})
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
                al_sym("fslot"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{19}),
            sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("pend")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w2p_enc_val",
              al_sym("est"),
              al_sym("fslot"),
              sexp(al_sym("+"), al_sym("depth"), int64_t{1})
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  );
}

/// Piece 5 of rt_w2p_enc_val: remaining immediate tags and unserializable fallback.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_piece_5() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{6}))
          ),
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{2}),
        sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("sign")),
        sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("nl")),
        sexp(
          al_sym("call-void"),
          "rt_w2p_enc_bytes",
          al_sym("est"),
          sexp(al_sym("+"), sexp(al_sym("-"), al_sym("w"), int64_t{6}), int64_t{24}),
          sexp(al_sym("shl"), al_sym("nl"), int64_t{2})
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("is_rem"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("est")),
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("is_rem"), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("est")),
                int64_t{48}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{4}))
            ),
            sexp(
              al_sym("fn_p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
            ),
            sexp(
              al_sym("ar"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16})
            ),
            sexp(
              al_sym("nenv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24})
            ),
            sexp(
              al_sym("sv"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{32})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_w2p_enc_u8", al_sym("est"), int64_t{20}),
          sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("fn_p")),
          sexp(al_sym("call-void"), "rt_w2p_enc_u64", al_sym("est"), al_sym("ar")),
          sexp(al_sym("call-void"), "rt_w2p_enc_u32", al_sym("est"), al_sym("nenv")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w2p_enc_val",
            al_sym("est"),
            al_sym("sv"),
            sexp(al_sym("+"), al_sym("depth"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nenv")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ev"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{4})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{40}
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_enc_val",
                al_sym("est"),
                al_sym("ev"),
                sexp(al_sym("+"), al_sym("depth"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
                  int64_t{0}
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0})
  );
}

/// Rebuilds rt_w2p_enc_val from quoted pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_enc_val_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w2p_enc_val",
        sexp(
          sexp(al_sym("est"), al_sym("i64")),
          sexp(al_sym("v"), al_sym("val")),
          sexp(al_sym("depth"), al_sym("i64"))
        ),
        al_sym("->"),
        nullptr,
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit")))
          ),
          sexp(
            al_sym("if"),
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
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("f"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                      int64_t{0}
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                int64_t{0},
                al_sym("f")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("f"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{4}),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
              sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{3}),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("est")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("depth"), int64_t{256}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2p_enc_abort", al_sym("est"), int64_t{0}),
            sexp(al_sym("ret"))
          )
        )
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            xa_air_rt_w2p_enc_val_piece_1(),
            xa_air_rt_w2p_enc_val_piece_2(),
            al_list(
              xa_air_rt_w2p_concat(
                al_list(
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tg"), int64_t{5})),
                  al_list(xa_air_rt_w2p_concat(al_list(xa_air_rt_w2p_enc_val_piece_3(), xa_air_rt_w2p_enc_val_piece_4())))
                )
              )
            ),
            xa_air_rt_w2p_enc_val_piece_5()
          )
        )
      )
    )
  );
}

/// Part 14 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_encode_impl .. rt_w2p_dec_fail (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_encode_impl",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("is_remote"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_ext_bytes_prescan_no_host_chk",
            sexp(al_sym("val->i64"), al_sym("v"))
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0}, int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0}, int64_t{2})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("est"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{56}))
            ),
            sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{0}, al_sym("msg")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{16},
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("msg")), int64_t{8}),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{24},
            sexp(al_sym("and"), al_sym("is_remote"), int64_t{255})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{32}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{40}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ep"),
            int64_t{48},
            sexp(al_sym("shr"), al_sym("is_remote"), int64_t{8})
          ),
          sexp(al_sym("call-void"), "rt_w2p_enc_val", al_sym("est"), al_sym("v"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ep2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("est"))),
              sexp(
                al_sym("fmsg"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{0})
              ),
              sexp(
                al_sym("used"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{8})
              ),
              sexp(
                al_sym("ek"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ep2"), int64_t{40})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fmsg"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0}, al_sym("ek"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("old_fl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fmsg")),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fmsg")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), al_sym("old_fl"), sexp(al_sym("shl"), int64_t{1}, int64_t{60})),
                  al_sym("used")
                )
              ),
              sexp(al_sym("ret"), al_sym("fmsg"), int64_t{0})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wire_encode_status",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("is_remote"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("fmsg"), al_sym("i64")), sexp(al_sym("ek"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_encode_impl", al_sym("v"), al_sym("is_remote")),
        sexp(
          al_sym("ret"),
          al_sym("fmsg"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("fmsg"), int64_t{0}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wire_encode",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("is_remote"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("fmsg"), al_sym("i64")), sexp(al_sym("ek"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_encode_impl", al_sym("v"), al_sym("is_remote")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fmsg"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("fmsg"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ek"), int64_t{1}),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_eb_escape")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ek"), int64_t{2}),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ek"), int64_t{3}),
              sexp(al_sym("call-void"), "rt_sb_stack_err"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ek"), int64_t{4}),
                sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_unser"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_dec_fail",
      sexp(sexp(al_sym("cst"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cst")))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24}),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_msg_err"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Piece 1 of rt_w2p_dec_val: wire tag fetch and primitive/string/symbol decoders.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_dec_val_piece_1() {
  return sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("op"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1})),
    sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("cur")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{1}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("xv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("cur"), int64_t{8})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}), int64_t{3}),
              al_sym("xv")
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{0}),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{5}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rlst"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("cont"), al_sym("i64"), int64_t{1}),
          sexp(
            al_sym("sb_fast"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("<"), al_sym("depth"), int64_t{256})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cont"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("el"), al_sym("val"), sexp(nullptr)),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
              ),
              sexp(
                al_sym("e0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
              ),
              sexp(al_sym("fast"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("and"), al_sym("sb_fast"), sexp(al_sym("u<"), al_sym("c0"), al_sym("e0"))),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eop"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("eop"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cst")),
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("c0"), int64_t{1})
                    ),
                    sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("eop"), int64_t{1}),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{9}), al_sym("e0"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("xv"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}), int64_t{3}),
                          al_sym("xv")
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cst")),
                            int64_t{0},
                            sexp(al_sym("+"), al_sym("c0"), int64_t{9})
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("el"),
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}))
                          ),
                          sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("eop"), int64_t{4}),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{5}), al_sym("e0"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("slen"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                            )
                          ),
                          sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("u<="), al_sym("slen"), int64_t{4096}),
                            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p0"), al_sym("slen")), al_sym("e0"))
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cst")),
                              int64_t{0},
                              sexp(al_sym("+"), al_sym("p0"), al_sym("slen"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("el"),
                              sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("p0"), al_sym("slen"))
                            ),
                            sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("eop"), int64_t{3}),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{5}), al_sym("e0"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("slen"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                              )
                            ),
                            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), int64_t{5}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("u<="), al_sym("slen"), int64_t{67108864}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p0"), al_sym("slen")), al_sym("e0"))
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cst")),
                                int64_t{0},
                                sexp(al_sym("+"), al_sym("p0"), al_sym("slen"))
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("el"),
                                sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("p0"), al_sym("slen"))
                              ),
                              sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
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
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fast"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("el"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_dec_val",
                    al_sym("cst"),
                    sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cst")),
                      int64_t{16}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{24}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
                  sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get")))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
                  sexp(al_sym("hp-set"), al_sym("nxt")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("el")),
                  sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("rlst")),
                  sexp(
                    al_sym("set!"),
                    al_sym("rlst"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("rlst"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("el"), al_sym("rlst"))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
              ),
              sexp(
                al_sym("ne"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("nc"), al_sym("ne")),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("nc")), int64_t{0})
                ),
                int64_t{5}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cst")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("nc"), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("cont"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tl"), al_sym("val"), sexp(nullptr)),
            sexp(
              al_sym("c1"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
            ),
            sexp(
              al_sym("e1"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              al_sym("sb_fast"),
              sexp(al_sym("u<"), al_sym("c1"), al_sym("e1")),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{0})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cst")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("c1"), int64_t{1})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("tl"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_dec_val",
                  al_sym("cst"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cst")),
                    int64_t{16}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("acc"), al_sym("val"), al_sym("tl")),
              sexp(al_sym("rc"), al_sym("val"), al_sym("rlst")),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rc")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("obj"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rc")), int64_t{1})
                  ),
                  sexp(
                    al_sym("nx"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("obj")),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
                    sexp(al_sym("u<"), al_sym("obj"), al_sym("ne"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("obj")),
                    int64_t{16},
                    al_sym("acc")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                    sexp(al_sym("val->i64"), al_sym("acc"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("acc"), al_sym("rc")),
                sexp(al_sym("set!"), al_sym("rc"), al_sym("nx"))
              )
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        )
      )
    )
  );
}

/// Piece 2 of rt_w2p_dec_val: f64, pid, and cons/list decoders.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_dec_val_piece_2() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{3}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{67108864}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p0"), al_sym("slen")), al_sym("end"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p0"), al_sym("slen"))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("p0"), al_sym("slen"))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{4}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{4096}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p0"), al_sym("slen")), al_sym("end"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p0"), al_sym("slen"))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("p0"), al_sym("slen"))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{6}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("cnt"), int64_t{33554432}),
              sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("end"), al_sym("p0")))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("p0")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("cnt"))
              ),
              sexp(
                al_sym("sb_fast"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(al_sym("<"), al_sym("depth"), int64_t{256})
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("el"), al_sym("val"), sexp(nullptr)),
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
                  ),
                  sexp(
                    al_sym("e0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
                  ),
                  sexp(al_sym("fast"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("and"), al_sym("sb_fast"), sexp(al_sym("u<"), al_sym("c0"), al_sym("e0"))),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eop"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("eop"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cst")),
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("c0"), int64_t{1})
                        ),
                        sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("eop"), int64_t{1}),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{9}), al_sym("e0"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("xv"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}), int64_t{3}),
                              al_sym("xv")
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cst")),
                                int64_t{0},
                                sexp(al_sym("+"), al_sym("c0"), int64_t{9})
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("el"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}))
                              ),
                              sexp(al_sym("set!"), al_sym("fast"), int64_t{1})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("eop"), int64_t{4}),
                            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{5}), al_sym("e0"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("slen"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                                )
                              ),
                              sexp(al_sym("sp0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), int64_t{5}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("u<="), al_sym("slen"), int64_t{4096}),
                                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("sp0"), al_sym("slen")), al_sym("e0"))
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cst")),
                                  int64_t{0},
                                  sexp(al_sym("+"), al_sym("sp0"), al_sym("slen"))
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("el"),
                                  sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("sp0"), al_sym("slen"))
                                ),
                                sexp(al_sym("set!"), al_sym("fast"), int64_t{2})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("eop"), int64_t{3}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{5}), al_sym("e0"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("slen"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                                  )
                                ),
                                sexp(al_sym("sp0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), int64_t{5}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("u<="), al_sym("slen"), int64_t{67108864}),
                                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("sp0"), al_sym("slen")), al_sym("e0"))
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("cst")),
                                    int64_t{0},
                                    sexp(al_sym("+"), al_sym("sp0"), al_sym("slen"))
                                  ),
                                  sexp(
                                    al_sym("set!"),
                                    al_sym("el"),
                                    sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("sp0"), al_sym("slen"))
                                  ),
                                  sexp(al_sym("set!"), al_sym("fast"), int64_t{2})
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
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("fast"), int64_t{1}),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16},
                    al_sym("el")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("fast"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("set!"),
                          al_sym("el"),
                          sexp(
                            al_sym("call"),
                            "rt_w2p_dec_val",
                            al_sym("cst"),
                            sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cst")),
                              int64_t{16}
                            ),
                            int64_t{0}
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("vobj"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
                        ),
                        sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                        sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("vobj"), al_sym("ns")),
                          sexp(al_sym("u<"), al_sym("vobj"), al_sym("ne"))
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("vobj")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16},
                          al_sym("el")
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_rem_slot",
                          sexp(
                            al_sym("+"),
                            al_sym("vobj"),
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                          ),
                          sexp(al_sym("val->i64"), al_sym("el"))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Piece 3 of rt_w2p_dec_val: map, vector, and packed-vector decoders.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_dec_val_piece_3() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{7}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("cnt"), int64_t{16777216}),
              sexp(
                al_sym("u>"),
                sexp(al_sym("shl"), al_sym("cnt"), int64_t{1}),
                sexp(al_sym("-"), al_sym("end"), al_sym("p0"))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("p0")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("m"), al_sym("val"), sexp(al_sym("call"), "rt_b_make_map")),
              sexp(
                al_sym("sb_fast"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(al_sym("<"), al_sym("depth"), int64_t{256})
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("mk"), al_sym("val"), sexp(nullptr)),
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
                  ),
                  sexp(
                    al_sym("e0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
                  ),
                  sexp(al_sym("kfast"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("and"), al_sym("sb_fast"), sexp(al_sym("u<"), al_sym("c0"), al_sym("e0"))),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("kop"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("kop"), int64_t{4}),
                        sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{5}), al_sym("e0"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("slen"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                            )
                          ),
                          sexp(al_sym("kp0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("u<="), al_sym("slen"), int64_t{4096}),
                            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("kp0"), al_sym("slen")), al_sym("e0"))
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("cst")),
                              int64_t{0},
                              sexp(al_sym("+"), al_sym("kp0"), al_sym("slen"))
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("mk"),
                              sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("kp0"), al_sym("slen"))
                            ),
                            sexp(al_sym("set!"), al_sym("kfast"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("kop"), int64_t{1}),
                          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c0"), int64_t{9}), al_sym("e0"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("xv"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c0")), int64_t{1})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}), int64_t{3}),
                              al_sym("xv")
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cst")),
                                int64_t{0},
                                sexp(al_sym("+"), al_sym("c0"), int64_t{9})
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("mk"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}))
                              ),
                              sexp(al_sym("set!"), al_sym("kfast"), int64_t{1})
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("kfast"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("mk"),
                      sexp(
                        al_sym("call"),
                        "rt_w2p_dec_val",
                        al_sym("cst"),
                        sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cst")),
                          int64_t{16}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("mv"), al_sym("val"), sexp(nullptr)),
                    sexp(
                      al_sym("c1"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
                    ),
                    sexp(
                      al_sym("e1"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
                    ),
                    sexp(al_sym("vfast"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("and"), al_sym("sb_fast"), sexp(al_sym("u<"), al_sym("c1"), al_sym("e1"))),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("vop"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vop"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cst")),
                            int64_t{0},
                            sexp(al_sym("+"), al_sym("c1"), int64_t{1})
                          ),
                          sexp(al_sym("set!"), al_sym("vfast"), int64_t{1})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("vop"), int64_t{1}),
                            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c1"), int64_t{9}), al_sym("e1"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("xv"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{1})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}), int64_t{3}),
                                al_sym("xv")
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cst")),
                                  int64_t{0},
                                  sexp(al_sym("+"), al_sym("c1"), int64_t{9})
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("mv"),
                                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("xv"), int64_t{3}))
                                ),
                                sexp(al_sym("set!"), al_sym("vfast"), int64_t{1})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("vop"), int64_t{3}),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c1"), int64_t{5}), al_sym("e1"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("slen"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{1})
                                  )
                                ),
                                sexp(al_sym("vp0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c1"), int64_t{5}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("u<="), al_sym("slen"), int64_t{67108864}),
                                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("vp0"), al_sym("slen")), al_sym("e1"))
                                ),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("cst")),
                                    int64_t{0},
                                    sexp(al_sym("+"), al_sym("vp0"), al_sym("slen"))
                                  ),
                                  sexp(
                                    al_sym("set!"),
                                    al_sym("mv"),
                                    sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("vp0"), al_sym("slen"))
                                  ),
                                  sexp(al_sym("set!"), al_sym("vfast"), int64_t{1})
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), al_sym("vop"), int64_t{4}),
                                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("c1"), int64_t{5}), al_sym("e1"))
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("slen"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{1})
                                    )
                                  ),
                                  sexp(al_sym("vp0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c1"), int64_t{5}))
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("u<="), al_sym("slen"), int64_t{4096}),
                                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("vp0"), al_sym("slen")), al_sym("e1"))
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("cst")),
                                      int64_t{0},
                                      sexp(al_sym("+"), al_sym("vp0"), al_sym("slen"))
                                    ),
                                    sexp(
                                      al_sym("set!"),
                                      al_sym("mv"),
                                      sexp(al_sym("call"), "rt_intern_buf_ptr", al_sym("vp0"), al_sym("slen"))
                                    ),
                                    sexp(al_sym("set!"), al_sym("vfast"), int64_t{1})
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
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("vfast"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("set!"),
                        al_sym("mv"),
                        sexp(
                          al_sym("call"),
                          "rt_w2p_dec_val",
                          al_sym("cst"),
                          sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cst")),
                            int64_t{16}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("m"),
                    sexp(al_sym("call"), "rt_fbip_map_put", al_sym("m"), al_sym("mk"), al_sym("mv"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{10}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("is_rem"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            ),
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("-"), al_sym("sv"), int64_t{2}), int64_t{16})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("cur"), int64_t{8})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w2p_sbin_register", al_sym("m")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(al_sym("or"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), int64_t{2})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("op"), int64_t{8}),
        sexp(al_sym("=="), al_sym("op"), int64_t{11})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("raw0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            ),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                int64_t{4168},
                int64_t{4312}
              )
            ),
            sexp(
              al_sym("raw_v"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                  sexp(al_sym("!="), al_sym("is_rem"), int64_t{0}),
                  sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("raw0"), int64_t{32}), int64_t{0})
                ),
                sexp(al_sym("or"), al_sym("raw0"), int64_t{-4294967296LL}),
                al_sym("raw0")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("cur"), int64_t{8})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              al_sym("hdr")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{8},
              al_sym("raw_v")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Piece 4 of rt_w2p_dec_val: remaining container, bigint, and fallback decoders.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_dec_val_piece_4() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{12}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            ),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{12})),
            sexp(al_sym("lbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nl"), int64_t{2}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("sign"), int64_t{1}),
                sexp(al_sym("!="), al_sym("sign"), int64_t{-1})
              ),
              sexp(al_sym("=="), al_sym("nl"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("nl"), int64_t{65536}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p0"), al_sym("lbytes")), al_sym("end"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("loadx"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("p0")),
                sexp(al_sym("-"), al_sym("nl"), int64_t{1}),
                int64_t{4},
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p0"), al_sym("lbytes"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), int64_t{24}, al_sym("lbytes")), int64_t{7}),
                  int64_t{-8}
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{48})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("sign")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("nl")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("totb"), int64_t{24}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("totb"))),
                int64_t{-8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{24})),
              sexp(al_sym("i64->ptr"), al_sym("p0")),
              al_sym("lbytes")
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("call"),
                "rt_big_norm",
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{6}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("op"), int64_t{12}),
        sexp(al_sym("=="), al_sym("op"), int64_t{21}),
        sexp(al_sym("=="), al_sym("op"), int64_t{16}),
        sexp(al_sym("=="), al_sym("op"), int64_t{17}),
        sexp(al_sym("=="), al_sym("op"), int64_t{18})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4})),
            sexp(
              al_sym("eb"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{21})
                ),
                int64_t{8},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{18}),
                  int64_t{1},
                  int64_t{4}
                )
              )
            ),
            sexp(
              al_sym("maxc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{21})
                ),
                int64_t{33554430},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{18}),
                  int64_t{268435456},
                  int64_t{134217724}
                )
              )
            ),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{12}),
                int64_t{136},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{21}),
                  int64_t{56},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{16}),
                    int64_t{88},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{17}),
                      int64_t{184},
                      int64_t{248}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("*"), al_sym("cnt"), al_sym("eb")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("cnt"), al_sym("maxc")),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p0"), al_sym("dbytes")), al_sym("end"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p0"), al_sym("dbytes"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("dbytes")), int64_t{7}),
                  int64_t{-8}
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{8},
              al_sym("cnt")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("totb"), int64_t{16}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("totb"))),
                int64_t{-8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("dbytes"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                sexp(al_sym("i64->ptr"), al_sym("p0")),
                al_sym("dbytes")
              )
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
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("op"), int64_t{13}),
        sexp(al_sym("=="), al_sym("op"), int64_t{14})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nf"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("op"), int64_t{13}),
                int64_t{120},
                int64_t{152}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nf"), int64_t{33554432}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("cur"), int64_t{4})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tval"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_dec_val",
                  al_sym("cst"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cst")),
                  int64_t{16}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("tval")), int64_t{7}),
                int64_t{3}
              ),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("c2"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{0})
                ),
                sexp(
                  al_sym("e2"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cst")), int64_t{8})
                ),
                sexp(al_sym("dbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nf"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("c2"), al_sym("dbytes")), al_sym("e2")),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cst")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("c2"), al_sym("dbytes"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("+"), int64_t{16}, al_sym("dbytes"))),
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{8},
                  al_sym("tval")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("dbytes"), int64_t{0}),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                    sexp(al_sym("i64->ptr"), al_sym("c2")),
                    al_sym("dbytes")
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
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{15}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{4}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("slen"), int64_t{67108864}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p0"), al_sym("slen")), al_sym("end"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("p0"), al_sym("slen"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bstr"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("p0"), al_sym("slen"))
              ),
              sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{0},
              int64_t{8392}
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{8},
              al_sym("bstr")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{24},
              al_sym("slen")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("sp"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{19}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("is_rem"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}), al_sym("end"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pend"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cp"),
            int64_t{0},
            sexp(al_sym("+"), al_sym("cur"), int64_t{8})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fslot"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_dec_val",
                  al_sym("cst"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cst")),
                  int64_t{16}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0},
                int64_t{6320}
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{8},
                al_sym("fslot")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{16},
                al_sym("pend")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_w1s_fut_weak_reg", al_sym("fp"), al_sym("pend"), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst"))),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{56})),
                    int64_t{0},
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("fp"), int64_t{5}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("op"), int64_t{20}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("is_rem"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), int64_t{20}), al_sym("end"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fn_p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
            ),
            sexp(
              al_sym("ar"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
            ),
            sexp(
              al_sym("nenv"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16}
                )
              )
            ),
            sexp(al_sym("p0"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{20}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("nenv"), int64_t{65536}),
              sexp(al_sym("u>"), al_sym("nenv"), sexp(al_sym("-"), al_sym("end"), al_sym("p0")))
            ),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("p0")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sv"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_dec_val",
                  al_sym("cst"),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cst")),
                  int64_t{16}
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("clo"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_alloc_clo",
                    al_sym("fn_p"),
                    al_sym("ar"),
                    al_sym("nenv"),
                    al_sym("sv")
                  )
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("nenv")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ev"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w2p_dec_val",
                        al_sym("cst"),
                        sexp(al_sym("+"), al_sym("depth"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cst")),
                        int64_t{16}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cobj"),
                        al_sym("i64"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("clo")), int64_t{4})
                      ),
                      sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                      sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("u>="), al_sym("cobj"), al_sym("ns")),
                        sexp(al_sym("u<"), al_sym("cobj"), al_sym("ne"))
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cobj")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{40},
                        al_sym("ev")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          al_sym("cobj"),
                          sexp(al_sym("+"), int64_t{40}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                        ),
                        sexp(al_sym("val->i64"), al_sym("ev"))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("ret"), al_sym("clo"))
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
  );
}

/// Rebuilds rt_w2p_dec_val from quoted pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_dec_val_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w2p_dec_val",
        sexp(sexp(al_sym("cst"), al_sym("i64")), sexp(al_sym("depth"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("depth"), int64_t{256}),
          sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1s_sb_tick")
        )
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cst"))),
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
                ),
                sexp(
                  al_sym("end"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
                ),
                sexp(
                  al_sym("is_rem"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("cur"), al_sym("end")),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_dec_fail", al_sym("cst")))
              )
            ),
            al_list(
              xa_air_rt_w2p_concat(
                al_list(
                  xa_air_rt_w2p_dec_val_piece_1(),
                  xa_air_rt_w2p_dec_val_piece_2(),
                  xa_air_rt_w2p_dec_val_piece_3(),
                  xa_air_rt_w2p_dec_val_piece_4()
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 15 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_wire_decode .. rt_xheap_copy (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_lock_part_15() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wire_decode",
      sexp(sexp(al_sym("msg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("msg"))),
          sexp(
            al_sym("fl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{16})
          ),
          sexp(
            al_sym("is_rem"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{62}), int64_t{1})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("fl"), int64_t{4294967295LL})
          ),
          sexp(al_sym("beg"), al_sym("i64"), sexp(al_sym("+"), al_sym("msg"), int64_t{24})),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("beg"), al_sym("plen"))),
          sexp(
            al_sym("cst"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("is_rem"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), al_sym("fl"), sexp(al_sym("shl"), int64_t{1}, int64_t{60})),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_w2p_hold_gc_pressure")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cst")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("beg")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{8}, al_sym("end")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{24}, al_sym("is_rem"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_dec_val", al_sym("cst"), int64_t{0})
            ),
            sexp(al_sym("cp2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cst"))),
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cp2"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("!="), al_sym("is_rem"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp2"), int64_t{0}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp2"), int64_t{8})
              )
            ),
            sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
              al_sym("v"),
              sexp(nullptr)
            ),
            al_sym("ok")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_xheap_copy",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("msg"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_wire_encode", al_sym("v"), int64_t{0})
          ),
          sexp(
            al_sym("one"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(al_sym("tcr"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("one")),
          int64_t{0},
          sexp(al_sym("or"), al_sym("msg"), int64_t{1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69656})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69664})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69672})),
          int64_t{0},
          al_sym("one")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69680})),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69688})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_wire_decode", al_sym("msg")),
          sexp(al_sym("call"), "rt_w2p_pool_rec_clear"),
          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_msg_err"))
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Returns Wave 2 Parallel spinlocks, perm allocator, thread TC, msg/sbin, and wire codec routines.
[[nodiscard]] AlVal xa_air_rt_w2p_lock_codec_routines() {
  return xa_air_rt_w2p_concat(
    al_list(
      xa_air_rt_w2p_lock_part_01(),
      xa_air_rt_w2p_lock_part_02(),
      xa_air_rt_w2p_lock_part_03(),
      xa_air_rt_w2p_lock_part_04(),
      xa_air_rt_w2p_lock_part_05(),
      xa_air_rt_w2p_lock_part_06(),
      xa_air_rt_w2p_lock_part_07(),
      xa_air_rt_w2p_lock_part_08(),
      xa_air_rt_w2p_lock_part_09(),
      xa_air_rt_w2p_lock_part_10(),
      xa_air_rt_w2p_sbin_register_routines(),
      xa_air_rt_w2p_lock_part_11(),
      xa_air_rt_w2p_lock_part_12(),
      xa_air_rt_w2p_lock_part_13(),
      al_list(xa_air_rt_w2p_enc_val_form()),
      xa_air_rt_w2p_lock_part_14(),
      al_list(xa_air_rt_w2p_dec_val_form()),
      xa_air_rt_w2p_lock_part_15()
    )
  );
}

